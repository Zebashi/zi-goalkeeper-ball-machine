# Body Structure Prototype v1 / የሰውነት መዋቅር ፕሮቶታይፕ

Drawing: `design/body-structure-prototype.png`
3D model: `design/body-structure-prototype.scad` (OpenSCAD, all mm)

ይህ የመጀመሪያ ፕሮቶታይፕ ዲዛይን ነው። ከመገጣጠምዎ በፊት ሞተሮቹንና ጎማዎቹን በእጅዎ ይያዙ፤ የሞተር ሻፍት መጠንና የመገጣጠሚያ ቀዳዳዎች እንደተገዛው ዕቃ መስተካከል አለባቸው።

## Main dimensions / ዋና መጠኖች

| Item | Size |
| --- | --- |
| Ball (size 5) | Ø 220 mm |
| Shooting wheels | 2 × Ø 200 mm, 60 mm wide, rubber tyre |
| Gap between wheel faces | 190 mm nominal, adjustable 170-205 mm |
| Wheel centre distance | 390 mm at nominal gap |
| Head width | about 590 mm |
| Base frame | 700 mm wide × 700 mm long |
| Ball centre height | about 600 mm |
| Overall machine | about 850 long × 700 wide × 950 high mm |
| Tilt | -5° to +35°, screw jack, locked by hand |
| Pan (left/right) | ±30° on turntable, locked by hand in v1 |
| Hopper | inclined chute, 5 balls |

Wheel surface speed at 2,000 rpm is about 75 km/h; at the motor's
2,550 rpm rating about 96 km/h. Ball speed will be lower. Start testing
at low speed and with the widest gap (205 mm), then close the gap in
5 mm steps. Never start at 170 mm.

## Structure / መዋቅሩ

1. **Base:** 30×30×2 mm square steel tube frame, 700×700 mm. Two
   Ø150 mm transport wheels at the back, two adjustable feet at the
   front, push handle at the back. Battery/power supply sits low in
   the centre so the machine does not tip when it shoots.
2. **Turntable:** 520×520×5 mm steel plate on a central pivot with
   four small support rollers, or a heavy-duty lazy-susan bearing.
   A locking pin every 10° holds the pan angle. In v1 pan is set by
   hand; a worm-gear DC motor can drive it in v2. A small MG996R
   servo is NOT strong enough to turn the whole head.
3. **Head:** two side frames carrying the motors. Each motor sits on a
   slotted plate so its wheel can slide left/right to set the gap;
   four M8 bolts lock each plate. The head pivots for tilt on a
   Ø20 mm shaft through two pillow-block bearings; a screw jack
   (trailer jack or threaded rod with hand wheel) sets and locks tilt.
4. **Wheels and motors:** each Ø200 mm rubber wheel is fixed to its
   motor shaft with a machined hub adapter. Add a support bearing
   above each wheel on an arm from the head frame so ball pressure
   does not bend the motor shaft. Confirm with the motor seller that
   the motor may run shaft-vertical; if not, mount the motors flat
   and drive the wheels by belt and pulleys instead.
5. **Hopper and feeder:** two parallel rails 240 mm apart, inclined
   about 15°, holding 5 balls. At the bottom a feeder gate worked by
   the MG996R servo releases one ball at a time into the wheels.
   The gate must hold the next ball back while one ball is released.
6. **Guards:** steel mesh or polycarbonate panels cover the top,
   sides and back of both wheels. Only the front ball exit and the
   rear chute opening stay open. No guard, no test.
7. **Control box:** at the back, away from the firing line: Arduino,
   motor drivers, START/STOP buttons, speed and interval knobs, and a
   physical emergency stop that cuts motor power directly.

## Cut list (steel, approximate) / የብረት ዝርዝር

| Material | Qty |
| --- | --- |
| Square tube 30×30×2 mm | about 12 m total |
| Square tube 25×25×2 mm (hopper, handle, guards) | about 6 m |
| Steel plate 5 mm (turntable, motor plates, brackets) | about 0.6 m² |
| Steel mesh for guards | about 1.5 m² |
| Ø20 mm shaft (tilt pivot) | 650 mm |
| Pillow-block bearings for Ø20 mm shaft | 2 |
| Transport wheels Ø150 mm | 2 |
| Adjustable feet M12 | 2 |
| Bolts M8 with nuts and washers | 40 |
| Screw jack or M16 threaded rod + hand wheel | 1 |

Lengths are for quoting at a welding workshop; the welder should
confirm each cut against the actual motors and wheels before welding.

## Build order / የሥራ ቅደም ተከተል

1. Weld the base frame; fit transport wheels, feet and handle.
2. Fit turntable plate, pivot, rollers and pan locking pin.
3. Build the head frame with tilt pivot, bearings and screw jack.
4. Fit motors on slotted plates; fit wheels and top support bearings.
   Set the gap to 205 mm first. Spin each wheel by hand: no rubbing,
   no wobble.
5. Fit hopper rails and feeder gate; test feeding with motors OFF.
6. Fit all guards. Fit control box and emergency stop.
7. First power test: wheels removed, then wheels fitted at lowest
   speed, nobody in front, one ball, widest gap.
8. Close the gap 5 mm at a time and raise speed slowly, recording
   gap, speed setting and shot distance at each step.

## Safety / ደህንነት

- Guards on before any powered test.
- Emergency stop cuts motor power even if the Arduino freezes.
- Keep everyone out of the firing line during tests.
- The machine can recoil and vibrate: lock the feet, chock the
  transport wheels, and re-check bolts after the first sessions.
- Never reach into the chute or wheel area while power is on.
