# NAFSAN DOG R1 – 3D-printed ESP32 robot dog

![NAFSAN DOG R1](Images/dog_iso.png)

A four-legged robot dog. It walks, trots, turns, sits, lies down, gives its paw, does a play bow, dances, wags its tail, barks, looks around and avoids obstacles on its own. It can also follow your hand.

- **Moves on** 9 hobby servos (2 per leg + 1 for the neck).
- **Wags its tail** with a yellow TT gear motor.
- **Sees with** an HC-SR04P (the eyes in its head).
- **Brain:** an ESP32 NodeMCU-32S (USB-C) with a PCA9685 servo board and a small DRV8833 driver for the tail motor.
- **Phone control:**
  - Android: an App Inventor app over Bluetooth.
  - iPhone, iPad, or anything with a browser: the dog makes its own Wi-Fi hotspot and serves its controller page at **http://192.168.4.1**.

Everything is made from basic hobby parts: SG90 / MG90S servos, a TT motor, an HC-SR04P, 2 × 18650 cells and a 5 V buck converter. No soldering on the boards: everything plugs onto header pins with Dupont wires.

This is the third brain for the same dog, next to the Arduino and BBC micro:bit editions. What's different in the ESP32 edition:

- **The ESP32 deck.** A small printed plate carries the ESP32 (lying pins-up in a cradle, so Dupont wires plug straight onto it) and the PCA9685, which drives the 8 leg servos. The neck servo runs straight from ESP32 GPIO 13.
- **The tail motor driver.** A DRV8833 on the floor drives the tail motor from two PCA9685 outputs.
- **A taller chassis.** The walls are **14 mm taller** (58 mm), so the Dupont plugs fit under the tail motor. The legs, the hip height and the ground clearance are unchanged.
- **The roof slot and the lever slot are gone.** There's no USB hole: take the roof off to plug in USB-C the first time. After that, upload new programs **over Wi-Fi**.
- **A passive buzzer** barks.

![The dog trotting with its tail wagging (from the animation)](Images/dog_animation_preview.gif)

**▶ Watch the 3D animation:** [Images/dog_animation.mp4](Images/dog_animation.mp4). It starts with the
electronics kit, puts the dog together, then shows the trot with a wagging tail, turning, the walk gait, sit,
give paw, play bow, dance, push-ups, look around, lie down, auto avoid and follow me. The legs, head and tail
are driven by a copy of the robot program. (It was made for the micro:bit edition; the ESP32 dog is 14 mm taller in the body but moves the same way.)

| Folder | What's inside |
|---|---|
| `STL/` | **The print files: 2 beds for a 200 × 200 mm printer**, already laid out in print orientation, plus previews. `STL/single_parts/` has each part alone, for reprints or smaller printers. `STL/by_colour/ALL_COLOURS_220mm/` = all parts on one 220 × 220 mm layout as 3 STLs, one per colour (blue, orange, translucent). |
| `CAD/` | Parametric source (Python). `dog_generator.py` = the parts, `check_fit.py` = fit and collision tests, `bed_layouts.py` = print beds, `colour_parts.py` = print files by colour, `kit_models.py` = true-colour models of the electronics, `animate.py` = the 3D animation. `check_fit_report.txt` = the latest test result. |
| `Firmware/` | The ESP32 program: the Arduino sketch **`NafsanDog_ESP32/`**, plus ready-made **`NafsanDog_ESP32_full.bin`** (first flash, no Arduino IDE needed) and **`NafsanDog_ESP32.bin`** (Wi-Fi updates). |
| `PhoneApp/` | **`NafsanDog_Android.aia`** (MIT App Inventor project, Bluetooth) and **`NafsanDog_WiFi_iPhone.html`** (the Wi-Fi page; the dog serves it itself). `build_app.py` regenerates both. |
| `Images/` | Rendered views, the electronics kit (`dog_electronics_kit.png`), bed previews, the 2D design sheet (`dog_2D_design_sheet.png` / `.svg`), the wiring diagram (`dog_wiring_diagram.png` / `.svg`), the step-by-step assembly pictures (`guide/`) and the 3D animation (`dog_animation.mp4`). |
| `Nafsan Dog Robot R1 (ESP32) - Build Guide.pdf` | **This guide as a printable PDF**, with all the pictures. `CAD/build_guide_pdf.py` rebuilds it after you edit this README. |

---

## 1. How it works

Each leg has two servos, like a real dog's shoulder and elbow:

- **Hip servo** (in the side wall of the chassis, shaft pointing out): swings the thigh forward and back.
- **Knee servo** (in the printed thigh): bends the shin. The knees point backwards, like a dog's.

A **neck servo** in the roof turns the head left and right, so the HC-SR04 eyes can look around.
A **TT gear motor** under the roof turns a small crank. Its pin runs in a slot in the tail lever,
so the tail wags ±19° while the motor spins one way. A DRV8833 board drives the motor (motor channel **M1** = PCA9685 outputs 8 / 9).

Walking uses a **trot** (diagonal legs step together, faster) or a **walk** (one leg at a time,
slower but steadier). You switch between them in the app. All 4 thighs are identical and all 4
shins are identical, so you print 4 of each.

### Honeycomb body and brick-compatible studs

- **Honeycomb:** the side walls and the roof have honeycomb holes, the same pattern as NAFSAN Robot 1 (5.2 mm hexagons, 2.4 mm webs).
  You can see the electronics inside. The parts stay light, and they still print without supports.
- **Studs that fit LEGO® bricks: 2 × 4 on top, 2 × 4 underneath.** 8 studs (2 × 4) on the roof, between the two text lines, plus 2 on the front and 2 on the back, all standard 4.8 mm studs on the standard 8 mm brick grid.
  Under the body, in front of the battery and beside the buck converter, are 8 matching **sockets** (2 × 4) that take the studs of a 2 × 4 brick or plate from below.
  (Studs pointing down can't print, because the floor lies on the print bed.)
  Eight points hold far better than two, so you can build bigger things on the dog: a rider, a sensor holder, a cargo box, a trailer hitch, a nameplate.
  `check_fit.py` checks that a 2 × 4 brick on the roof or in the sockets, and a 1 × 2 brick on the front or back, stays clear of the legs, head and tail through their whole range.

| Walking | Sitting |
|---|---|
| ![walking](Images/dog_walking.png) | ![sitting](Images/dog_sitting.png) |

| Side | Inside (roof removed) |
|---|---|
| ![side](Images/dog_side.png) | ![inside](Images/dog_inside.png) |

Main sizes: chassis 128 × 66 × 58 mm + 4 mm roof. The whole dog is about 175 × 146 × 176 mm
(L × W × H, head and tail included). The hip axes are 100 mm apart and 80 mm above the ground,
with 33 mm clearance under the battery. Thigh 45 mm, shin 50 mm.

**Where the ESP32 sits.** The ESP32 deck lies on 4 pads on the floor, between the neck and the tail motor, with the ESP32's USB-C end towards the front. The DRV8833 for the tail is on the floor at the rear, and the main power switch is in the **back wall**. To plug in USB, take the 4 roof screws out and lift the roof. After the first upload, new programs can go over Wi-Fi.

### 2D design sheet

All views to scale with the main dimensions, and every part numbered (`Images/dog_2D_design_sheet.png`, or the `.svg` to zoom or print sharp):

![2D design sheet](Images/dog_2D_design_sheet.png)

## 2. Parts list

All the electronics, drawn to scale with the colours and markings of the real parts:

![The electronics kit](Images/dog_electronics_kit.png)

| Qty | Part | Notes |
|---|---|---|
| 1 | **ESP32 NodeMCU-32S, USB-C** (38 pins, ESP-32S / WROOM-32 module) | 25.5 × 51.5 mm, pin rows 22.9 mm (0.9") apart. The cradle has 0.4 mm play; check that yours matches before printing. |
| 1 | **PCA9685** 16-channel 12-bit PWM / servo board (Adafruit-style, 62.5 × 25.4 mm) | The servo outputs. Address 0x40: leave the address pads open. |
| 1 | Passive buzzer (module or bare) | The horn and the beeps, on GPIO 25 |
| 2 | M2.5 × 6 self-tapping screws | PCA9685 onto the deck's 2 inner posts |
| — | Dupont jumper wires **female–female** (about 20) and a USB-C **data** cable | |
| 1 | **DRV8833** dual motor driver module (small red 2 × 6-pin board) | Drives the tail motor |
| 8 | **MG90S** metal-gear micro servo (recommended) or SG90, each with its single-arm horn and screws | The legs carry the whole dog. **MG90S is strongly recommended** for all 8 leg servos; SG90 plastic gears strip and sag. |
| 1 | SG90 micro servo | Neck (light load, SG90 is fine) |
| 1 | TT gear motor (yellow, 3–6 V, 1:48), straight or single-shaft | The tail, on the DRV8833 |
| 1 | **HC-SR04P** ultrasonic sensor (the 3.3–5 V version) | The eyes. The plain 5 V HC-SR04 does not work reliably at 3.3 V. |
| 1 | 2 × 18650 battery holder + 2 × 18650 cells | 7.4 V |
| 1 | 5 V buck converter, **3 A or more** (MP1584EN 3 A mini, a 5 V 3 A RC UBEC, or an XL4015) | Powers everything. Never wire the 7.4 V battery straight to a board. |
| 1 | KCD1 mini rocker switch (cut-out 19 × 13 mm) | In the back wall |
| 1 | 470–1000 µF / 10 V capacitor | Across the 5 V output, stops resets |
| 4 | M3 × 10 screws | Roof to the 4 corner posts (they cut their own thread) |
| 1 | M3 × 10 screw | Tail pivot |
| 2 + 2 | M3 × 25 screws + M3 nuts | TT motor under the roof |
| 18 + 9 | M2 self-tapping ear screws + horn screws | Included with the servos |
| 2 | Velcro straps, 16 mm wide, ~20 cm | Battery holder |
| 1 | Small zip tie | Holds the HC-SR04P in the head |
| — | Double-sided foam tape, thin hook-up wire, heat-shrink | |
| 4 | Optional: rubber feet (heat-shrink tube or silicone tips) | Better grip on smooth floors |

## 3. Printing

Two jobs. Both files are in `STL/`, laid out for a **200 × 200 mm bed** (each layout fits inside 190 × 190 mm), every part in its print orientation:

| File | On the bed | Layout | Supports |
|---|---|---|---|
| `NAFSAN_DOG_BED_1_chassis_cover_4shins.stl` | Chassis (open side up) + roof cover + 4 shins | 182 × 140 × 58 mm | none |
| `NAFSAN_DOG_BED_2_head_4thighs_tail_crank_deck.stl` | Head (face down) + 4 thighs + tail + tail crank + **ESP32 deck** | 187 × 142 × 41 mm | none |

| Bed 1 | Bed 2 |
|---|---|
| ![bed 1](Images/bed_1_layout.png) | ![bed 2](Images/bed_2_layout.png) |

**Settings:** PLA or PETG, 0.2 mm layers, 3 walls, 25 % infill (use 40 % for the thighs and shins if
your slicer allows per-object settings). No supports, no brim needed.

- The horn pockets are on the bed side of the thighs and shins. Turn on elephant-foot compensation
  (or use a light first-layer squish) so the pockets keep their size.
- The head prints face down: the eye holes and the engraved nose are on the first layer.
- The "NAFSAN / DOG R1" lettering is engraved 0.8 mm into the roof. Fill it with white paint or a paint marker.
- The honeycomb holes in the side walls have flat tops (3 mm bridges), so they print without supports. The front and back
  The studs print lying sideways. They come out fine, but if yours are rough on top, a quick sand gives a smoother click.
- Studs too tight or too loose on LEGO® bricks? Change `STUD_D` (default 4.85 mm) in `CAD/lego.py` by ±0.05 mm. Sockets: `SOCKET_D` (default 5.0 mm) by ±0.1 mm.
- Smaller printer? Use `STL/single_parts/` (the biggest part, the chassis, is 128 × 66 mm).

### Printing in three colours (blue, orange, translucent) on a 220 × 220 mm bed

`STL/by_colour/ALL_COLOURS_220mm/` has all 13 parts on one 220 × 220 mm layout, saved as **3 STL files, one per colour**:

| Print | Filament | File | Parts |
|---|---|---|---|
| 1 | Blue | `NAFSAN_DOG_PLATE_220_BLUE_parts.stl` | chassis + 4 thighs + tail crank |
| 2 | Orange | `NAFSAN_DOG_PLATE_220_ORANGE_parts.stl` | head + 4 shins + tail |
| 3 | Translucent | `NAFSAN_DOG_PLATE_220_TRANSLUCENT_parts.stl` | roof cover |

- **The ESP32 deck** doesn't fit on this plate: print `STL/single_parts/DOG_08_esp32_deck_x1.stl` in any colour.
- **Single-colour printer:** print the 3 files one after the other, changing filament in between.
- **Multi-colour printer:** load all 3 together as one object with 3 parts. They share one layout, so you get one print.

![all parts on one 220 mm plate](Images/plate_220_all_colours.png)

![the dog in blue, orange and translucent](Images/dog_colours.png)

To use other colours, edit `COLOUR` in `CAD/colour_parts.py` and run it again.

## 4. Measure first (2 minutes with calipers)

Servos and horns differ slightly between makers. The defaults are typical SG90 / MG90S sizes. If
yours differ, change the number at the top of `CAD/dog_generator.py`, then run the scripts again (section 10).

| Parameter | Default | What it is |
|---|---|---|
| `SV_L`, `SV_W` | 22.8, 12.2 | Servo case length and width |
| `FL_Z` | 15.9 | Case bottom to the underside of the mounting ears |
| `FL_HOLE` | 27.8 | Distance between the 2 ear screw holes |
| `HORN_ARM` | 15.0 | Horn centre to the centre of the rounded arm tip |
| `HORN_ROOT_W`, `HORN_TIP_W`, `HORN_T` | 5.8, 4.0, 1.6 | Horn arm width at the hub, at the tip, and thickness |
| `HORN_FIT`, `SV_FIT` | 0.2, 0.3 | Clearances. Raise them if the horn or the servo is too tight. |
| `TT_HOLE_DX`, `TT_HOLE_DY` | 20.0, 8.75 | TT motor: shaft to the 2 mounting holes |

Quick test: print one thigh first (7 g). Press a horn into its pocket and push a servo into its
window. If both fit, print everything.

## 5. Wiring

![Wiring diagram](Images/dog_wiring_diagram.png)

For a sharp version you can zoom or print, open `Images/dog_wiring_diagram.svg` (regenerated by
`CAD/dog_wiring.py`).

The ESP32 is drawn as you see it in the robot: from below, pins up, with each pin's name next to it.

**Power**

```
 BATTERY + ──► back-wall SWITCH ──► BUCK IN+     BUCK OUT+ (5.0 V) ──► PCA9685 V+ terminal
 BATTERY – ──────────────────────► BUCK IN–     BUCK OUT– ─────────► PCA9685 – terminal
                                                + 470–1000 µF capacitor across OUT+ / OUT–
 PCA9685 left header V+ ──► ESP32 5V        PCA9685 right header V+ / GND ──► DRV8833 VCC / GND
```

- **Set the buck to 5.0 V with a multimeter BEFORE you connect it.**
- The V+ terminal feeds the 8 leg servos. The header jumpers feed the ESP32, the DRV8833 and the neck servo.
- The battery and buck sit under the floor. Their wires come up through the hole in the floor, at the front.

**Signals**

| From | To | Note |
|---|---|---|
| ESP32 **GPIO 21 / GPIO 22** | PCA9685 **SDA / SCL** (right header) | I²C |
| ESP32 **3V3** | PCA9685 **VCC** (right header) | Logic power for the PCA9685 |
| ESP32 **GND** | PCA9685 **GND** (left header) | |
| Front-left **hip** / **knee** servo | PCA9685 **0** / **1** (= S1 / S2) | Servo plugs: brown on GND (board edge), red on V+, orange on PWM |
| Front-right hip / knee | 2 / 3 (S3 / S4) | |
| Rear-left hip / knee | 4 / 5 (S5 / S6) | |
| Rear-right hip / knee | 6 / 7 (S7 / S8) | |
| **Neck** servo signal (orange) | **GPIO 13** | Its red goes to the 5 V wire, its brown to GND (solder + heat-shrink, as in the diagram) |
| PCA9685 **8 / 9** (PWM row) | DRV8833 **IN1 / IN2** | The tail motor signals |
| **Tail** TT motor | DRV8833 **OUT1 / OUT2** | Swap the 2 wires to spin the other way (the tail wags either way) |
| HC-SR04P **TRIG / ECHO** | **GPIO 26 / GPIO 27** | 4 jumper wires up the neck, leave a loose loop |
| HC-SR04P **VCC / GND** | PCA9685 left header **VCC** (3.3 V) / ESP32 GND | 3.3 V, never V+ |
| Buzzer **+ / −** | **GPIO 25** / GND | The bark |

Label each servo cable (FL-H, FL-K, … NECK) before you build the legs. It saves a lot of guessing.

## 6. Assembly

**Tools:** small Phillips screwdriver, 2.5 mm Allen key, soldering iron, side cutters, multimeter,
and **a box or a stack of books about 8 cm high** to lift the dog while you fit the legs.

### Which part goes where

| Part | Where it goes | Fixed with |
|---|---|---|
| Chassis (printed, dark) | The body. Hip servos in the side walls, the ESP32 deck on the floor pads, power switch in the back wall, battery and buck underneath. | — |
| 4 × hip servo (MG90S) | In the 4 side-wall windows, pushed in from outside, shaft outward near the top | 2 ear screws each |
| 2 × 18650 holder | Under the floor, cells facing down | 2 velcro straps through the 4 slots |
| Buck converter | Under the floor, in front of the battery | Foam tape |
| ESP32 deck (printed) + ESP32 + PCA9685 | On the 4 floor pads, ESP32 USB-C end to the front | Foam tape |
| DRV8833 + buzzer | On the floor at the rear, under the tail motor | Foam tape |
| Rocker switch | In the back wall | Clips in |
| Roof cover (printed, translucent or orange) | On top, the neck at the front | 4 × M3 × 10 into the corner posts |
| TT gear motor | Under the roof at the rear, shaft up through the big hole | 2 × M3 × 25 from the top + 2 nuts |
| Neck servo (SG90) | In the roof's front window, from the top, shaft up | 2 ear screws |
| Crank + tail (printed) | Crank on the motor shaft, tail on the pivot boss | M3 × 10 pivot screw |
| 4 × knee servo (MG90S) | In the thighs, pushed in from the outer face | 2 ear screws each |
| 4 thighs, 4 shins (printed) | On the hip and knee servo shafts, from the outside | The horn screw |
| HC-SR04P + head (printed) | Eyes slide into the head from behind, head on the neck servo | Zip tie + horn screw |

![Which part goes where](Images/guide/guide_00_parts_map.png)

### Step 1: Hip servos into the side walls

![Step 1: hip servos](Images/guide/guide_01_hip_servos.png)

Push each hip servo into its window **from the outside**, shaft pointing outward and near the top.
The ears rest on the outer face of the wall. Fix with the 2 ear screws into the pilot holes. The
cable stays inside the chassis and runs along the floor to the PCA9685.

> **Servo screws:** the pilot holes are 2.0 mm, sized for the small M2 self-tapping screws that come with SG90 / MG90S servos.
> Turn each screw in slowly and straight, and stop as soon as the ear is held: PLA is hard and a tiny screw snaps easily.
> Still hard to turn? Open the hole with a 2 mm drill, or set `PILOT = 2.1` in `CAD/dog_generator.py` and reprint.
> Too loose? Set it to 1.9 mm.

### Step 2: Battery and buck converter

![Step 2: battery and buck converter](Images/guide/guide_02_battery_buck.png)

Underneath the floor: the battery holder in the middle (cells facing down so you can change them),
held by 2 velcro straps through the 4 slots. **Set the buck converter to 5.0 V before you connect
anything to it**, then stick it with foam tape in front of the battery. The power wires go up
through the hole in the floor.

### Step 3: Power switch, motor driver and the ESP32 deck

![Step 3: board](Images/guide/guide_03_board.png)

1. Clip the rocker switch into the cut-out in the **back wall** and wire it between the battery + and the buck IN+.
2. Stick the **DRV8833** (pins up) and the buzzer on the floor at the rear, with foam tape.
3. Put a strip of foam tape on each of the deck cradle's 2 ledges. Press the **ESP32** in **pins up** (its metal module facing down), with the USB-C socket at the cradle's open end.
4. Screw the **PCA9685** onto its posts with 2 × M2.5 self-tapping screws in the inner posts.
5. Stick the deck on the 4 raised pads with foam tape, with the ESP32's **USB-C end to the front**. The straps pass under it.
6. Wire the power and the short jumpers (section 5):
   - Buck 5 V OUT+ / OUT– go into the PCA9685's V+ terminal, with the capacitor across them.
   - PCA9685 left header V+ goes to the ESP32 5V pin.
   - ESP32 21 / 22 / 3V3 go to the PCA9685 SDA / SCL / VCC.
   - PCA9685 right header V+ / GND go to the DRV8833 VCC / GND.
   - PCA9685 8 / 9 go to the DRV8833 IN1 / IN2.

### Step 4: Under the roof

![Step 4: roof](Images/guide/guide_04_roof.png)

- **TT motor:** shaft up through the big hole at the rear of the roof, gearbox underneath. 2 × M3 × 25
  from the top (the heads sit in the counterbores) with 2 nuts under the gearbox. Some TT gearboxes
  have a small plastic locating peg beside the shaft: if it stops the motor sitting flat, snip it off.
- **Neck servo:** drops into the front window from the top, shaft up, ears on the roof, 2 ear screws.

### Step 5: Crank and tail

![Step 5: tail](Images/guide/guide_05_tail.png)

Press the crank onto the motor shaft (the D-shaped hole only fits one way). It should be a snug push fit.
If it is too tight, open the hole with a 5.5 mm drill turned by hand. If it is loose, add a drop of glue, or make
`SHAFT_D` and `SHAFT_FLAT` 0.1 mm smaller in `dog_generator.py` and reprint. Put the tail lever over
the pivot boss with the crank pin in its slot and screw the M3 × 10 into the boss: **snug, not
tight**, the tail must swing freely. Turn the motor shaft by hand: the tail wags about ±19°.

### Step 6: Knee servos into the thighs

![Step 6: knee servos](Images/guide/guide_06_knee_servos.png)

Push each knee servo into a thigh **from the outer face** (the flat side without ribs), shaft at
the knee end pointing out. Fix with the 2 ear screws. Make all 4 the same.

### Step 7: Wire, flash, centre all 9 servos

![Step 7: wiring](Images/guide/guide_07_wiring.png)

1. **Wire everything** as in section 5. Plug the 8 leg servos into PCA9685 outputs 0–7 (brown on
   **GND** at the board edge, orange on **PWM**): front-left hip 0, knee 1 · front-right hip 2, knee 3 ·
   rear-left hip 4, knee 5 · rear-right hip 6, knee 7. The neck servo signal goes to **GPIO 13**. The knee servo cables come in through the
   notches at the top of the side walls. Do not fit the thighs and shins yet.
2. **Flash the program** (section 7). Switch on. All 9 servos go to 90° and the dog barks once.
   Leave it switched on for steps 8 and 9.

### Step 8: Fit the thighs (power ON)

![Step 8: thighs](Images/guide/guide_08_thighs.png)

**Lift the dog onto a box** so the legs hang free. Press a horn into the pocket on the inner face of
each thigh and push it onto the hip servo's shaft so the thigh points **straight down**. Turn the horn
one spline tooth at a time until it is as close as possible. Fix with the horn screw from the outside.

### Step 9: Fit the shins (power still ON)

![Step 9: shins](Images/guide/guide_09_shins.png)

Press a horn into each shin's pocket and push it onto the knee servo's shaft so the shin points
**straight forward**, level with the floor. Fix with the horn screw. When the dog stands up, the
knees bend backwards like a real dog's.

### Step 10: Eyes into the head, head onto the neck

![Step 10: head](Images/guide/guide_10_head.png)

Plug the 4 jumper wires onto the HC-SR04P pins (TRIG → GPIO 26, ECHO → GPIO 27, VCC → 3.3 V, GND). Slide the HC-SR04P into the head **from the back**,
pins down, eyes into the 2 holes, until it stops. Hold it with a zip tie through the 2 side slots.
Press the neck horn into the pocket under the chin, set the head on the neck servo **facing forward**
and fix it with the horn screw (the screwdriver goes through the hole in the top of the head). Leave
a loose loop in the 4 wires so the head can turn ±70°.

### Step 11: Roof on

![Step 11: roof](Images/guide/guide_11_roof.png)

Plug the tail motor into the DRV8833's OUT1 / OUT2 and check the eyes and the neck servo are wired
(section 5). Check every Dupont plug is pushed fully down: the tail motor sits just above the deck.
Put the roof on with the head at the front and fix it with 4 × M3 × 10 into the corner posts.

![Finished robot](Images/guide/guide_12_finished.png)

**Finally, run the joint test and trim the servos** (section 8) so it stands level.

## 7. The ESP32 program

The dog has no USB hole: for the first upload, take the roof off (or flash the ESP32 before you build it in). After that, use the Wi-Fi update.

**Option A – flash the ready-made file (no Arduino IDE needed):**

1. Plug the ESP32 into the computer with a USB-C **data** cable. If no serial port appears, install the CP210x or CH340 USB driver (whichever chip your board has).
2. Open the Espressif web flasher **https://espressif.github.io/esptool-js/** in Chrome or Edge. Set the baud rate to 460800, click **Connect** and pick the port.
3. Add **`Firmware/NafsanDog_ESP32_full.bin`** at flash address **0x0**, then click **Program**. If it can't connect, hold the board's **BOOT** button while it starts.
4. Press **EN** (reset). The blue LED on the ESP32 blinks briefly every 2 seconds: the robot is waiting for a phone.

**Option B – Arduino IDE (to change the program):**

1. Install the **esp32 by Espressif Systems** board package (version 3.x) in the Boards Manager.
2. Open `Firmware/NafsanDog_ESP32/NafsanDog_ESP32.ino`. `nafsan_esp32.h` comes with it.
3. Choose these settings, then **Upload**. No extra libraries are needed.
   - Board: **ESP32 Dev Module**
   - Partition Scheme: **Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)**
4. The settings are at the top of the sketch: `TRIM` (servo trims, section 8), `DIR` (servo directions), `STRIDE`, `LIFT`, `AVOID_CM` (gait and behaviour), `TAIL_SPEED` (how fast the tail wags, 0–255).

**Updates over Wi-Fi (no cable):**

1. Join the robot's Wi-Fi (phone apps section) and open **http://192.168.4.1/update**.
2. Pick **`NafsanDog_ESP32.bin`** (the small file, not `_full`).
3. To make your own, use Arduino IDE **Sketch → Export Compiled Binary**.

**Names:** the robot calls itself **NAFSAN-DOG-xxxx** on Bluetooth and on Wi-Fi. xxxx comes from the ESP32's own chip number, so a class full of robots never mixes them up. The Wi-Fi password is **nafsan123**. The serial monitor (115200 baud) prints both names at start-up and accepts the same commands.

**Blue LED on the ESP32:**

- Short blink every 2 s: waiting.
- Steady: a phone is connected.
- Double blink: auto mode.
- Fast blink: a show is running.

**Behaviour**

- **Manual:** hold a direction in the app. The dog walks while you hold and stops when you let go.
- **Auto avoid:** it walks forward. If something is closer than 25 cm it stops, barks, looks left and
  right, and turns towards the more open side (or backs off if both are blocked).
- **Follow me:** hold your hand in front of its eyes. Closer than 12 cm it backs off, 12–20 cm it
  stands and wags, further away (up to 50 cm) it walks towards you.
- **Bark:** played on the passive buzzer.
- **Failsafe:** the apps repeat the held button every 200 ms. If the phone goes silent or disconnects, the dog stops within 0.7 s.
- **Telemetry:** the app shows the distance the eyes see.
- **Joint limits:** thigh –85° … +30° (rear thighs ≤ –10°), knee 20° … 160°, head ±70°.
  `check_fit.py` tests this whole range for collisions, and every trick key-frame and the walking path.

**Commands** (one letter per line, the same over Bluetooth, Wi-Fi and USB serial). Any Android "Bluetooth serial terminal" app can send them too.

| Key | Action | Key | Action |
|---|---|---|---|
| F B L R S | forward, back, turn left, turn right, stop | G I H J | curves: fwd-left, fwd-right, back-left, back-right |
| 0–9, q | speed slow … fast | U u | body higher / lower |
| K k | trot / walk gait | P | stand |
| O Z | sit / lie down | X | give paw |
| Y E | play bow / dance | Q z | happy (wag + bark + bounce) / push-ups |
| < > ^ | look left / right / straight | T | look around |
| W w | tail wag on / off | V v | bark on / off |
| A N M | auto-avoid / follow me / manual | C | calibrate: every servo to 90° (dog on a box!) |
| ! | joint test | D | stop everything |

## 8. Joint test and trimming (after assembly)

**Lift the dog onto a box first** so the legs hang free.

**1. Joint test** — send `!` (or tap **JOINT TEST**). Each joint in turn swings 25° and back twice,
with a beep: FL hip, FL knee, FR hip, FR knee, RL hip, RL knee, RR hip, RR knee, then the head.
Every **thigh must swing forward** (towards the head), every **shin must swing forward**, and the
**head must turn left**. If one moves the wrong way, flip its sign in `DIR` in the sketch and
upload again. The defaults (`-1, -1, 1, 1, -1, -1, 1, 1, 1`) are right for most SG90 / MG90S
servos mounted as described: the left and right legs are mirror images.

**2. Calibrate** — send `C` (or tap **CALIBRATE**). Every servo goes to 90°:

- Each thigh should point straight down.
- Each shin should point straight forward, level.
- The head should look straight ahead.

A spline tooth is about 15–17°, so some joints will be a few degrees off. Correct them in the sketch:
`TRIM` (degrees, order FL-hip, FL-knee, FR-hip, FR-knee, RL-hip, RL-knee, RR-hip, RR-knee, neck). Upload again (Wi-Fi is easiest).

**3. Stand** — send `P` and put the dog on the floor. All 4 feet should touch, body level.

## 9. Phone apps

![Phone app](Images/phone_app.png)

**Android – App Inventor app over Bluetooth (`PhoneApp/NafsanDog_Android.aia`)**

1. Open **https://ai2.appinventor.mit.edu**, sign in and choose **Projects → Import project (.aia) from my computer**.
2. Then **Build → Android App (.apk)** and install it on the phone. To try it straight away instead, use the **MIT AI2 Companion** app with **Connect → AI Companion**.
3. Pair the phone with **NAFSAN-DOG-xxxx** once, in the phone's Bluetooth settings.
4. Open the app, tap **CONNECT** and pick the robot. Allow "Nearby devices" when asked.

**iPhone / iPad (and any phone, tablet or laptop) – Wi-Fi**

iPhones can't use the ESP32's Bluetooth Classic, so the robot also makes its own Wi-Fi hotspot.

1. Switch the robot on. In the phone's Wi-Fi settings, join **NAFSAN-DOG-xxxx** (password **nafsan123**). Stay connected even if the phone says "No internet".
2. Open **http://192.168.4.1** in Safari or Chrome. The controller page loads from the robot itself, so nothing needs installing.
3. **Share → Add to Home Screen** makes it open like an app.

`PhoneApp/NafsanDog_WiFi_iPhone.html` is a copy of that page.

Both apps have:

- **D-pad:** forward, back, turn left / right and 4 curves. Hold to walk, ■ to stop.
- **Speed slider** (1–10).
- **Tricks:** STAND, SIT, LIE DOWN, GIVE PAW, PLAY BOW, DANCE, HAPPY, PUSH-UPS, LOOK AROUND, BARK (hold) and TAIL (wag on / off).
- **Head:** ◀ HEAD, HEAD ●, HEAD ▶.
- **Modes:** MANUAL, AUTO AVOID, FOLLOW ME, BODY ▼ / ▲, GAIT (trot or walk).
- **Setup:** CALIBRATE, JOINT TEST, STOP ALL.
- **Live readout** of the distance the eyes see.

## 10. Changing the design

```
cd CAD
pip install manifold3d numpy pillow
python dog_generator.py        # parts + pictures (CAD/build, Images)
python check_fit.py            # must end with "ALL CHECKS PASSED"
python bed_layouts.py          # print beds -> STL/
python colour_parts.py         # 220 mm plate, 3 colour STLs -> STL/by_colour/
python design_sheet.py         # 2D design sheet -> Images/
python dog_wiring.py           # wiring diagram -> Images/
python assembly_guide.py       # step-by-step pictures -> Images/guide/ (a few minutes)
python kit_photo.py            # electronics kit picture -> Images/dog_electronics_kit.png
python animate.py              # 3D animation -> Images/dog_animation.mp4 + .gif (about 1 hour, needs ffmpeg)
python build_guide_pdf.py      # this README -> "Nafsan Dog Robot R1 (ESP32) - Build Guide.pdf" (needs Chrome or Edge)
cd ../PhoneApp
python build_app.py            # phone apps -> NafsanDog_Android.aia + NafsanDog_WiFi_iPhone.html
cd ../../Common
python build_firmware.py "Nafsan Dog Robot R1 (ESP32)"   # sketch -> .bin files (needs arduino-cli + the esp32 core)
```

**What `check_fit.py` tests (113 checks, all passing, see `CAD/check_fit_report.txt`):**

- **Parts:** every printed part is one solid piece.
- **Servos:** all 9 servos fit their windows with 0.3 mm clearance, can be pushed in, and every ear screw lines up with a solid pilot hole.
- **Horns:** each horn fits its pocket, has no more than 0.45 mm play and is locked against turning. Every horn screw can be reached with a screwdriver.
- **Roof, motor and tail:** the roof screws line up with the corner posts, the TT motor and its screws fit and clear the ESP32 deck and its Dupont and servo plugs, the crank pin drives the tail through a full turn with the tail clear of the roof, and the pivot screw grips the boss.
- **Head:** the HC-SR04P (with its plugs) slides into the head and is held there, the eyes stick out of their holes, and the zip tie fits.
- **Assembly:** nothing clashes in the assembled dog (servos, battery, buck, the ESP32 deck with its plugs, the DRV8833, switch, motor, screws). The deck and its plugs stay under the roof, and the rocker switch fits the back wall.
- **Motion:** each leg moves through its whole firmware range without hitting the body or its own servo; neighbouring legs never touch each other; the head turns ±70° and the tail makes a full cycle without hitting anything.
- **Brick studs:** the studs are the standard brick size on the 8 mm grid, and a 1 × 2 brick on the roof, front, back or under the body sits flat and stays clear of the battery, head, tail and all 4 legs through their whole range.
- **Standing and the program:** all 4 feet on the ground, 33 mm clearance, the program's geometry and joint limits match the model, the walking path at every speed and body height stays inside the tested range, every trick key-frame is reachable, sitting tilts nose-up, lying puts the belly down, and the dog stays balanced on 3 legs while giving the paw.

## 11. Troubleshooting

| Problem | Fix |
|---|---|
| Nothing happens at power-on | Check that the buck converter gives 5.0 V and is wired to the PCA9685's V+ terminal the right way round. Then check the jumper from the PCA9685 left header V+ to the ESP32 5V pin. The ESP32's red power LED must be on. |
| The serial monitor says "PCA9685 not found" | Check the 4 I²C jumpers: SDA → 21, SCL → 22, VCC → 3V3, GND → GND. Leave the PCA9685's address pads open (0x40). |
| The computer doesn't see the ESP32 | Use a USB-C **data** cable (not charge-only) and install the CP210x / CH340 driver. To upload, hold **BOOT** while the upload starts. |
| Android can't find the robot | Pair it first in the phone's Bluetooth settings (NAFSAN-DOG-xxxx). Turn the robot off and on, and make sure no other phone is connected to it. |
| iPhone: the page doesn't load | Check that the phone is still on the NAFSAN-DOG Wi-Fi (it may jump back to your home Wi-Fi). Type **http://** in front of 192.168.4.1. Turn off mobile data, or iOS's "Private Relay", if it keeps trying the internet. |
| The ESP32 resets when the servos or motors move | The buck converter is too weak or set too low. Use the size in the parts list, set to 5.0 V, and charge the cells. Don't run it from USB power alone. |
| Servos twitch when the legs move or the tail starts | The buck must give 5 V at 3 A or more, with the capacitor. Check all grounds are joined. Charge the cells. |
| A leg moves the wrong way | Run the joint test (`!`) and flip that joint's `DIR` sign (section 8). |
| Walks in circles / a leg drags | Check the trims (section 8). In calibrate pose all thighs straight down, all shins level. |
| Sags, can't stand up, servos hot | Use MG90S servos for the legs. Lower the body (`u`). Check the battery is charged. |
| Head doesn't turn | Neck servo signal on GPIO 13, and its red wire on 5 V (not 3V3). |
| Tail doesn't wag | Check the jumpers PCA9685 8 / 9 → DRV8833 IN1 / IN2, the DRV8833's VCC / GND and the motor on OUT1 / OUT2. If your DRV8833 has no pull-up on EEP, link EEP to VCC. Test: send `W`. The pivot screw may be too tight. |
| Eyes always read 0 or -- | Use an HC-SR04P (3.3 V version). TRIG on GPIO 26, ECHO on GPIO 27, VCC on 3.3 V. Check the wires didn't pull out when the head turned. |
| Slips on smooth floors | Add rubber tips to the feet. Use the walk gait and a slower speed. |

## Licence

© 2026 NAFSAN ROBOTICS. The whole project (3D designs, STL files, pictures, this guide and all code
in `CAD/`, `Firmware/` and `PhoneApp/`) is licensed **CC BY-NC-SA 4.0**: free to build, change and
share for **non-commercial** use, with credit, under the same licence. Selling printed parts, kits
or robots made from these files needs written permission. See [LICENSE](LICENSE).

ESP32 is a trademark of Espressif Systems (Shanghai) Co., Ltd. NAFSAN ROBOTICS is not connected with or endorsed by Espressif. App Inventor is a project of MIT. LEGO® is a trademark of the LEGO Group, which does not sponsor or endorse this project.
