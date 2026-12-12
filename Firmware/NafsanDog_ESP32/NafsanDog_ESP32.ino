// ============================================================================
//  NAFSAN DOG R1 - ESP32 edition: 3D-printed robot dog, Bluetooth / Wi-Fi
// ============================================================================
//  Hardware : ESP32 NodeMCU-32S (USB-C) + PCA9685 servo board + 1 x DRV8833 (tail motor)
//             8 x SG90 / MG90S leg servos on PCA9685 outputs 0..7 = S1..S8
//             (per leg: HIP swings the thigh, KNEE bends the leg)
//               S1 FL hip  S2 FL knee  S3 FR hip  S4 FR knee
//               S5 RL hip  S6 RL knee  S7 RR hip  S8 RR knee
//             1 x SG90 neck servo: signal on GPIO13, power (red / brown) from the 5 V buck
//             HC-SR04P eyes in the head: TRIG -> GPIO26, ECHO -> GPIO27, VCC -> 3V3
//             TT gear motor + crank = wagging tail, on M1 (DRV8833 IN1/IN2 <- PCA9685 8/9)
//             passive buzzer on GPIO25 barks
//             2 x 18650 -> switch -> 5 V 3 A buck -> PCA9685 V+, DRV8833 VCC, ESP32 5V
//  Phone app: Android: PhoneApp/NafsanDog_Android.aia (App Inventor, Bluetooth)
//             iPhone : join Wi-Fi "NAFSAN-DOG-xxxx" (password nafsan123), open http://192.168.4.1
//  Arduino IDE: board "ESP32 Dev Module", Partition Scheme "Minimal SPIFFS (1.9MB APP with OTA)"
//
//  Commands:  F forward  B back  L turn left  R turn right  S stop
//             G fwd-left I fwd-right  H back-left  J back-right (curves)
//             0..9 speed (slow..fast)   q fastest
//             U / u  body higher / lower        K trot (fast)   k walk (4-beat, steady)
//             P stand   O sit   Z lie down      Y play bow      E dance   z push-ups
//             X give paw   Q happy (wag + bark + bounce)        T look around
//             W / w  tail wag on / off          V / v  bark on / off
//             < > look left / right   ^ look straight ahead
//             A auto obstacle-avoid  N follow-me (keeps a hand's distance)  M manual
//             C calibrate: every servo to 90 deg (lift the dog first!)
//             !  joint test: each joint in turn swings FORWARD, then the head turns LEFT
//             D  stop everything     #  app hello: failsafe + distance telemetry
//
//  CAD/check_fit.py reads the numbers and the key frames below and tests them against the 3D model.
// ============================================================================
#include "nafsan_esp32.h"

// servo order everywhere: FL hip, FL knee, FR hip, FR knee, RL hip, RL knee, RR hip, RR knee, NECK

// ---------------- calibration ----------------
// fine trim in degrees, after the horns are fitted in calibrate pose (see the guide)
const float TRIM[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
// Run the joint test ('!'): every joint must move FORWARD (thigh towards the head,
// shin towards the head) and the head must turn LEFT. If one moves the other way, flip its 1 / -1.
const float DIR[9] = {-1, -1, 1, 1, -1, -1, 1, 1, 1};

// ---------------- geometry (matches the 3D model, do not change) ----------------
const float L1 = 45.0;         // thigh: hip axis -> knee axis (mm)
const float L2 = 50.0;         // shin: knee axis -> foot centre (mm)
const float STAND_H = 74.0;    // hip axis -> foot centre when standing (mm)
// joint limits, tested collision-free in CAD/check_fit.py
// hip = thigh angle from straight down (+ = forward), knee = bend (0 = straight leg),
// shin = hip + knee = shin angle from straight down
const float HIP_MIN = -85.0, HIP_MAX = 30.0, REAR_HIP_MAX = -10.0;
const float KNEE_MIN = 20.0, KNEE_MAX = 160.0;
const float SHIN_MIN = 0.0, SHIN_MAX = 150.0, REAR_SHIN_MAX = 70.0;
const float PAN_MIN = -70.0, PAN_MAX = 70.0;

// ---------------- tuning ----------------
const float STRIDE = 22;       // half step length (mm) walking straight
const float TURN = 16;         // half step length (mm) turning on the spot
const float STRIDE_MAX = 26;   // never more than this (curves add both)
const float REAR_X = -4;       // rear feet step 4 mm behind the hips (keeps the rear thighs clear)
const float LIFT = 18;         // how high a stepping foot lifts (mm)
const float HEIGHT_MIN = -8, HEIGHT_MAX = 8;   // body height adjust (mm)
const float MAX_STEP = 2.5;    // fastest foot movement outside the gait: mm per 20 ms tick
const uint32_t TICK_MS = 20;   // 50 Hz control loop
const uint32_t FAILSAFE_MS = 700;
const int AVOID_CM = 25;       // auto mode: obstacle closer than this -> look around, turn away
const int TAIL_SPEED = 200;    // tail motor speed on M1 (0..255)

// ---------------- scripted tricks (key frames) ----------------
// each frame: foot x of FL FR RL RR (mm), foot depth h of FL FR RL RR (mm), head pan (deg),
//             flags (1 = tail wags, 2 = bark at the start of the frame), time to get there (x10 ms)
typedef float Frame[11];
const Frame SIT[] = {
    {8, 8, -4, -4, 74, 74, 60, 60, 0, 0, 40},
    {8, 8, -4, -4, 74, 74, 44, 44, 0, 1, 50},
};
const Frame LIE[] = {
    {0, 0, 0, 0, 60, 60, 60, 60, 0, 0, 50},
    {0, 0, 0, 0, 41, 41, 41, 41, 0, 0, 60},
};
const Frame PAW[] = {          // sit, then give the front-left paw
    {8, 20, -4, -4, 74, 74, 44, 44, 0, 0, 60},
    {40, 20, -4, -4, 30, 74, 44, 44, 10, 1, 50},
    {46, 20, -4, -4, 12, 74, 44, 44, 10, 1, 30},
    {40, 20, -4, -4, 30, 74, 44, 44, 10, 1, 30},
    {46, 20, -4, -4, 12, 74, 44, 44, 10, 1, 30},
    {40, 20, -4, -4, 30, 74, 44, 44, 10, 1, 30},
    {8, 20, -4, -4, 74, 74, 44, 44, 0, 0, 50},
    {0, 0, 0, 0, 74, 74, 74, 74, 0, 0, 60},
};
const Frame BOW[] = {          // play bow: chest down, tail up and wagging
    {14, 14, 0, 0, 46, 46, 80, 80, 0, 3, 60},
    {14, 14, 0, 0, 46, 46, 80, 80, 25, 1, 40},
    {14, 14, 0, 0, 46, 46, 80, 80, -25, 1, 50},
    {14, 14, 0, 0, 46, 46, 80, 80, 0, 3, 40},
    {0, 0, 0, 0, 74, 74, 74, 74, 0, 0, 60},
};
const Frame DANCE[] = {
    {0, 0, 0, 0, 64, 64, 82, 82, 30, 1, 30},
    {0, 0, 0, 0, 82, 82, 64, 64, -30, 1, 30},
    {0, 0, 0, 0, 64, 64, 82, 82, 30, 1, 30},
    {0, 0, 0, 0, 82, 82, 64, 64, -30, 1, 30},
    {10, -10, 10, -10, 66, 80, 80, 66, 0, 1, 30},
    {-10, 10, -10, 10, 80, 66, 66, 80, 0, 1, 30},
    {10, -10, 10, -10, 66, 80, 80, 66, 0, 1, 30},
    {-10, 10, -10, 10, 80, 66, 66, 80, 0, 1, 30},
    {0, 0, 0, 0, 56, 56, 56, 56, 0, 3, 40},
    {0, 0, 0, 0, 82, 82, 82, 82, 0, 1, 25},
    {0, 0, 0, 0, 74, 74, 74, 74, 0, 0, 40},
};
const Frame HAPPY[] = {
    {0, 0, 0, 0, 70, 70, 70, 70, 15, 3, 20},
    {0, 0, 0, 0, 78, 78, 78, 78, -15, 1, 20},
    {0, 0, 0, 0, 70, 70, 70, 70, 15, 3, 20},
    {0, 0, 0, 0, 78, 78, 78, 78, -15, 1, 20},
    {0, 0, 0, 0, 70, 70, 70, 70, 0, 1, 20},
    {0, 0, 0, 0, 74, 74, 74, 74, 0, 1, 30},
};
const Frame LOOK[] = {
    {0, 0, 0, 0, 74, 74, 74, 74, 60, 0, 60},
    {0, 0, 0, 0, 74, 74, 74, 74, 60, 0, 50},
    {0, 0, 0, 0, 74, 74, 74, 74, -60, 0, 110},
    {0, 0, 0, 0, 74, 74, 74, 74, -60, 0, 50},
    {0, 0, 0, 0, 74, 74, 74, 74, 0, 0, 60},
};
const Frame PUSHUPS[] = {
    {0, 0, 0, 0, 50, 50, 74, 74, 0, 0, 50},
    {0, 0, 0, 0, 82, 82, 74, 74, 0, 0, 50},
    {0, 0, 0, 0, 50, 50, 74, 74, 0, 0, 50},
    {0, 0, 0, 0, 82, 82, 74, 74, 0, 0, 50},
    {0, 0, 0, 0, 74, 74, 74, 74, 0, 2, 50},
};

// ---------------- state ----------------
float fx[4] = {0}, fh[4] = {0};      // foot targets now: x forward of the hip, h below the hip (mm)
float tx[4] = {0}, th[4] = {0};      // where the feet are heading when not walking
float pan = 0, panTgt = 0;           // head angle (deg, + = left)
float height = 0;                    // body height adjust (mm)
int speedLevel = 6;                  // 1..10
bool trot = true;                    // gait: trot (diagonal pairs) or 4-beat walk
float vx = 0, wz = 0;                // walking command: forward (-1..1), turn left (-1..1)
float phase = 0;                     // gait phase 0..1
bool walking = false;
bool tailOn = false;                 // tail switched on by the app
uint32_t tailUntil = 0;              // tail wags until this time (happy moments)
bool calibrating = false;
bool testing = false;                // joint test running
enum { MANUAL, AVOID, FOLLOW };
int mode = MANUAL;
bool smartApp = false;
uint32_t stateUntil = 0;
int aState = 0;
int distL = 0, distR = 0;
const Frame* action = nullptr;
int actionLen = 0, actionIdx = 0;
bool holdLast = false;               // sit / lie: stay in the last frame
uint32_t frameStart = 0;
float fromX[4] = {0}, fromH[4] = {0}, fromPan = 0;
bool barking = false;                // 'V' held in the app: bark again and again
bool tailRunning = false;

// ---------------- sound: "woof" = 2 notes, played in the background ----------------
uint32_t barkT = 0;
int barkStage = 0;
void bark() { barkStage = 1; barkT = millis(); sound::tone(650, 70); }
void barkUpdate() {
  uint32_t t = millis() - barkT;
  if (barkStage == 1 && t >= 95) { barkStage = 2; sound::tone(520, 110); }
  else if (barkStage == 2 && t >= 205) barkStage = 0;
}

// ============================================================================
// leg l: 0 FL, 1 FR, 2 RL, 3 RR
bool isRear(int l) { return l >= 2; }

float servoDeg(int i, float deg) { return drv::angleUs(90 + DIR[i] * deg + TRIM[i]); }

void writeNeck(float deg) { pinservo::writeUs(PIN_EXTRA_SERVO, servoDeg(8, deg)); }

// foot at x (forward of the hip) and h (below the hip) -> hip, knee (deg), knees point back
void legIK(int l, float x, float h, float& hip, float& knee) {
  float d = sqrtf(x * x + h * h);
  d = clampf(d, fabsf(L1 - L2) + 1.0f, L1 + L2 - 0.5f);
  float phi = atan2f(x, h);
  float beta = acosf(clampf((L1 * L1 + d * d - L2 * L2) / (2 * L1 * d), -1, 1));
  float gam = acosf(clampf((L1 * L1 + L2 * L2 - d * d) / (2 * L1 * L2), -1, 1));
  hip = (phi - beta) * 180 / PI;
  knee = 180 - gam * 180 / PI;
  // keep inside the tested range (CAD/check_fit.py)
  hip = clampf(hip, HIP_MIN, isRear(l) ? REAR_HIP_MAX : HIP_MAX);
  knee = clampf(knee, KNEE_MIN, KNEE_MAX);
  float shinMax = isRear(l) ? REAR_SHIN_MAX : SHIN_MAX;
  if (hip + knee > shinMax) knee = shinMax - hip;
  if (hip + knee < SHIN_MIN) knee = SHIN_MIN - hip;
  knee = clampf(knee, KNEE_MIN, KNEE_MAX);
}

void writeAll() {
  float us[8];
  if (calibrating) {
    for (int i = 0; i < 8; i++) us[i] = servoDeg(i, 0);
    drv::servosUs(us, 8);
    writeNeck(0);
    return;
  }
  for (int l = 0; l < 4; l++) {
    float hip, knee;
    legIK(l, fx[l], fh[l], hip, knee);
    us[2 * l] = servoDeg(2 * l, hip);
    us[2 * l + 1] = servoDeg(2 * l + 1, knee - 90);
  }
  drv::servosUs(us, 8);
  writeNeck(clampf(pan, PAN_MIN, PAN_MAX));
}

void standTargets() {
  for (int l = 0; l < 4; l++) { tx[l] = 0; th[l] = STAND_H + height; }
}

template <size_t N> void startAction(const Frame (&a)[N], bool hold) {
  walking = false; vx = 0; wz = 0; calibrating = false;
  action = a; actionLen = N; actionIdx = 0; holdLast = hold; frameStart = millis();
  for (int l = 0; l < 4; l++) { fromX[l] = fx[l]; fromH[l] = fh[l]; }
  fromPan = pan;
  if (((int)action[0][9] & 2) != 0) bark();
}

void stopAll() {
  action = nullptr; walking = false; vx = 0; wz = 0; calibrating = false;
  standTargets();
  panTgt = 0;
}

void tail(bool on) {
  if (on == tailRunning) return;
  tailRunning = on;
  drv::motor(1, on ? TAIL_SPEED : 0);
}

// ---------------- gait ----------------
const float offT[4] = {0.0, 0.5, 0.5, 0.0};
const float offW[4] = {0.25, 0.75, 0.0, 0.5};
void gaitPose(float dt) {
  float period = 1300 - 70 * speedLevel;                // ms per full cycle: 1230 .. 600
  if (!trot) period *= 1.6;
  phase += dt / period;
  if (phase >= 1) phase -= 1;
  // trot: diagonal pairs (FL+RR, FR+RL); walk: RL, FL, RR, FR one after the other
  float duty = trot ? 0.5 : 0.75;                       // fraction of the cycle on the ground
  float h = STAND_H + height;
  for (int l = 0; l < 4; l++) {
    bool left = (l == 0 || l == 2);
    float a = vx * STRIDE + (left ? -wz : wz) * TURN;
    a = clampf(a, -STRIDE_MAX, STRIDE_MAX);
    float c = (l >= 2) ? REAR_X : 0;                    // centre of the step
    float p = phase - (trot ? offT[l] : offW[l]);
    if (p < 0) p += 1;
    if (p < 1 - duty) {                                 // swing: lift and move forward
      float s = p / (1 - duty);
      fx[l] = c - a + 2 * a * smooth(s);
      fh[l] = h - LIFT * sinf(PI * s);
    } else {                                            // stance: push back at constant speed
      float s = (p - (1 - duty)) / duty;
      fx[l] = c + a - 2 * a * s;
      fh[l] = h;
    }
  }
}

void drive(float x, float w) {
  action = nullptr; calibrating = false;
  if (!walking) { walking = true; phase = 0; }
  vx = x; wz = w;
}

void halt() { walking = false; vx = 0; wz = 0; standTargets(); }

// ---------------- joint test ----------------
// servo angle (deg from 90) of joint i in the standing pose; the neck looks ahead
float jointBase(int i) {
  if (i == 8) return 0;
  float hip, knee;
  legIK(i / 2, 0, STAND_H + height, hip, knee);
  return (i % 2 == 0) ? hip : knee - 90;
}

void setJoint(int i, float deg) {
  if (i == 8) writeNeck(deg);
  else drv::servoUs(i + 1, servoDeg(i, deg));
}

// each joint in turn swings 25 deg FORWARD (head: LEFT) and back, twice, with a rising beep.
// Runs step by step from the main loop (never blocks the phone link).
int tJoint = 0, tRep = 0, tStage = 0, tDeg = 0;
uint32_t tNext = 0;
void jointTest() {
  if (testing) return;
  stopAll();
  testing = true;
  tJoint = 0; tRep = 0; tStage = 0; tDeg = 0; tNext = millis();
}

void jointTestStep(uint32_t now) {
  if (!testing || now < tNext) return;
  float b = jointBase(tJoint);
  if (tStage == 0) {                              // start of a swing: beep
    beep(40, 1500 + 150 * tJoint);
    tDeg = 0; tStage = 1;
  }
  if (tStage == 1) {                              // forward, 5 deg every 25 ms
    setJoint(tJoint, b + tDeg);
    if (tDeg >= 25) { tStage = 2; tNext = now + 250; } else { tDeg += 5; tNext = now + 25; }
  } else if (tStage == 2) {                       // back
    setJoint(tJoint, b + tDeg);
    if (tDeg <= 0) { tStage = 3; tNext = now + 200; } else { tDeg -= 5; tNext = now + 25; }
  } else if (tStage == 3) {                       // next swing / next joint
    tStage = 0;
    if (++tRep >= 2) { tRep = 0; tJoint++; }
    if (tJoint >= 9) testing = false;
  }
}

// ---------------- commands ----------------
void handle(char c) {
  if (c >= '0' && c <= '9') { speedLevel = c - '0' + 1; return; }
  if (c == 'F') drive(1, 0);
  else if (c == 'B') drive(-1, 0);
  else if (c == 'L') drive(0, 1);
  else if (c == 'R') drive(0, -1);
  else if (c == 'G') drive(1, 0.7);
  else if (c == 'I') drive(1, -0.7);
  else if (c == 'H') drive(-1, -0.7);
  else if (c == 'J') drive(-1, 0.7);
  else if (c == 'S') { if (mode == MANUAL && walking) halt(); }
  else if (c == 'q') speedLevel = 10;
  else if (c == 'U') { height = min(height + 4, HEIGHT_MAX); if (!walking && !action) standTargets(); }
  else if (c == 'u') { height = max(height - 4, HEIGHT_MIN); if (!walking && !action) standTargets(); }
  else if (c == 'K') trot = true;
  else if (c == 'k') trot = false;
  else if (c == 'P') { mode = MANUAL; stopAll(); }
  else if (c == 'O') { mode = MANUAL; startAction(SIT, true); }
  else if (c == 'Z') { mode = MANUAL; startAction(LIE, true); }
  else if (c == 'X') { mode = MANUAL; startAction(PAW, false); }
  else if (c == 'Y') { mode = MANUAL; startAction(BOW, false); }
  else if (c == 'E') { mode = MANUAL; startAction(DANCE, false); }
  else if (c == 'Q') { mode = MANUAL; startAction(HAPPY, false); }
  else if (c == 'T') { if (!walking) startAction(LOOK, false); }
  else if (c == 'z') { mode = MANUAL; startAction(PUSHUPS, false); }
  else if (c == '<') panTgt = clampf(panTgt + 20, PAN_MIN, PAN_MAX);
  else if (c == '>') panTgt = clampf(panTgt - 20, PAN_MIN, PAN_MAX);
  else if (c == '^') panTgt = 0;
  else if (c == 'W') tailOn = true;
  else if (c == 'w') tailOn = false;
  else if (c == 'V') { barking = true; bark(); }
  else if (c == 'v') barking = false;
  else if (c == 'A') { mode = AVOID; aState = 0; action = nullptr; beep(80, 2200); }
  else if (c == 'N') { mode = FOLLOW; aState = 0; action = nullptr; beep(80, 2600); }
  else if (c == 'M') { mode = MANUAL; stopAll(); }
  else if (c == 'C') { mode = MANUAL; stopAll(); height = 0; calibrating = true; }
  else if (c == '!') { mode = MANUAL; jointTest(); }
  else if (c == 'D') { mode = MANUAL; stopAll(); barking = false; tailOn = false; sound::off(); barkStage = 0; }
  else if (c == '#') { smartApp = true; beep(60, 2600); }
}

// ---------------- auto modes ----------------
void autoAvoid(uint32_t now, int distCm) {
  if (aState == 0) {                                   // walk until something is close
    panTgt = 0;
    if (distCm < AVOID_CM) { halt(); bark(); aState = 1; stateUntil = now + 700; }
    else drive(1, 0);
  } else if (aState == 1) {                            // look left
    panTgt = 60;
    if (now > stateUntil) { distL = distCm; aState = 2; stateUntil = now + 1100; }
  } else if (aState == 2) {                            // look right
    panTgt = -60;
    if (now > stateUntil) { distR = distCm; aState = 3; panTgt = 0; }
  } else if (aState == 3) {                            // decide
    if (max(distL, distR) < AVOID_CM) { drive(-1, 0); aState = 4; stateUntil = now + 1500; }
    else { drive(0, distL > distR ? 1 : -1); aState = 5; stateUntil = now + 1800; }
  } else if (aState == 4) {                            // backed up: now turn
    if (now > stateUntil) { drive(0, random(2) ? 1 : -1); aState = 5; stateUntil = now + 2200; }
  } else if (now > stateUntil) aState = 0;
}

void followMe(uint32_t now, int distCm) {
  if (distCm < 12) { drive(-1, 0); tailUntil = 0; }
  else if (distCm < 20) { if (walking) halt(); tailUntil = now + 300; }   // close: wag!
  else if (distCm < 50) drive(1, 0);
  else if (walking) halt();
  panTgt = 0;
}

// ---------------- status LED (the ESP32 has no display) ----------------
void face() {
  if (calibrating || testing || action || walking) showFace(FACE_BUSY);
  else if (mode != MANUAL) showFace(FACE_AUTO);
  else if (phone::connected) showFace(FACE_READY);
  else showFace(FACE_ASLEEP);
}

// ---------------- start ----------------
void setup() {
  nafsanBegin();
  drv::motorsOff();
  standTargets();
  for (int l = 0; l < 4; l++) { fx[l] = tx[l]; fh[l] = th[l]; }
  for (int i = 0; i < 9; i++) {               // one servo at a time: gentle on the battery
    if (i < 8) {
      float hip, knee;
      legIK(i / 2, fx[i / 2], fh[i / 2], hip, knee);
      setJoint(i, (i % 2 == 0) ? hip : knee - 90);
    } else setJoint(8, 0);
    delay(120);
  }
  phone::start("DOG", handle);
  bark();
  tailUntil = millis() + 1500;                // hello wag
}

// 50 Hz motion loop; ultrasonic, auto modes, bark repeat + telemetry 10 x per second
uint32_t lastTick = 0, lastSlow = 0;
int slowN = 0;
void loop() {
  nafsanPoll();
  barkUpdate();
  uint32_t now = millis();
  jointTestStep(now);
  if (now - lastSlow >= 100) {
    lastSlow = now;
    int distCm = sonar::cm();
    if (!action && !testing) {
      if (mode == AVOID) autoAvoid(now, distCm);
      else if (mode == FOLLOW) followMe(now, distCm);
    }
    slowN++;
    if (barking && slowN % 5 == 0) bark();
    if (smartApp && slowN % 5 == 0) phone::send(String("Eyes ") + (distCm >= 400 ? String("--") : String(distCm)) + " cm");
    if (!phone::connected) smartApp = false;
  }
  float dt = now - lastTick;
  if (dt < TICK_MS) return;
  if (dt > 100) dt = TICK_MS;
  lastTick = now;
  // connection-lost failsafe (only with the app, which repeats held buttons)
  if (smartApp && mode == MANUAL && (walking || barking) && now - phone::lastCmd > FAILSAFE_MS) {
    halt();
    barking = false;
  }
  bool wag = tailOn || now < tailUntil;
  if (action) {                                        // key-framed trick
    const Frame& f = action[actionIdx];
    float s = (now - frameStart) / (f[10] * 10);
    if (s >= 1) s = 1;
    float e = smooth(s);
    for (int l = 0; l < 4; l++) {
      fx[l] = fromX[l] + (f[l] - fromX[l]) * e;
      fh[l] = fromH[l] + (f[4 + l] - fromH[l]) * e;
    }
    pan = fromPan + (f[8] - fromPan) * e;
    if (((int)f[9] & 1) != 0) wag = true;
    if (s >= 1) {
      for (int l = 0; l < 4; l++) { fromX[l] = fx[l]; fromH[l] = fh[l]; }
      fromPan = pan;
      if (actionIdx + 1 >= actionLen) {
        if (holdLast) {                                // sit / lie: stay until the next command
          for (int l = 0; l < 4; l++) { tx[l] = fx[l]; th[l] = fh[l]; }
          panTgt = pan;
        } else { standTargets(); panTgt = 0; }
        action = nullptr;
      } else {
        actionIdx++;
        frameStart = now;
        if (((int)action[actionIdx][9] & 2) != 0) bark();
      }
    }
  } else if (walking) {
    gaitPose(dt);
  } else {                                             // move smoothly to the target pose
    for (int l = 0; l < 4; l++) {
      fx[l] += clampf(tx[l] - fx[l], -MAX_STEP, MAX_STEP);
      fh[l] += clampf(th[l] - fh[l], -MAX_STEP, MAX_STEP);
    }
  }
  if (!action) pan += clampf(panTgt - pan, -4, 4);
  tail(wag && !calibrating && !testing);
  if (!testing) writeAll();
  face();
}
