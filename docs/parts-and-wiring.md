# Parts and wiring / ዕቃዎችና ሽቦ አገናኝ

> ይህ የቁጥጥር ፕሮግራም ነው። ማሽኑ ራሱ (ፍሬም፣ ጎማዎች፣ ሞተሮች) ለብቻው ይሠራል።
> This is the controller program. The machine itself (frame, wheels,
> motors) is built separately.

## Main parts / ዋና ዕቃዎች

| Part | Qty | Notes |
| --- | ---: | --- |
| Arduino Uno or Nano | 1 | Runs the firmware in `firmware/` |
| DC motor (12 V / 24 V, high torque) | 2 | One for each spinning wheel |
| Motor driver, PWM + DIR (e.g. Cytron MD10C 13 A) | 2 | Must exceed each motor's stall current |
| Spinning wheel with rubber tyre | 2 | Gap between wheels slightly less than ball diameter |
| Servo MG996R (metal gear) | 3 | Ball feeder, pan (left/right), tilt (up/down) |
| Potentiometer 10 kΩ | 2 | Speed knob and interval knob |
| Push button | 2 | START and STOP |
| Toggle switch | 1 | Fixed / random mode |
| Buzzer 5 V | 1 | Warning beep before each shot |
| LED + 220 Ω resistor | 1 | Status light |
| Battery or power supply | 1 | Sized for both motors; separate 5 V supply for servos |
| Emergency-stop switch | 1 | Cuts motor power directly, not only through Arduino |
| Fuse | 1 | On the motor power line |

Servo power: MG996R servos draw too much current for the Arduino 5 V pin.
Use a separate 5-6 V supply and join its ground (GND) to the Arduino GND.

## Wiring / ሽቦ አገናኝ

| Arduino pin | Connects to |
| --- | --- |
| D5 | Left motor driver PWM |
| D7 | Left motor driver DIR |
| D6 | Right motor driver PWM |
| D8 | Right motor driver DIR |
| D9 | Feeder servo signal |
| D10 | Pan servo signal |
| D11 | Tilt servo signal |
| D2 | START button to GND |
| D3 | STOP button to GND |
| D4 | Mode switch to GND (closed = random shots) |
| A0 | Speed potentiometer (middle pin) |
| A1 | Interval potentiometer (middle pin) |
| A2 | Buzzer |
| D12 | Status LED through 220 Ω resistor |

Potentiometer outer pins go to 5 V and GND.

## Calibration / ማስተካከል

1. Test with the wheels removed: START should spin the motors up, beep,
   move the feeder servo, and repeat every 3-10 seconds.
2. Fit the wheels and guards. Test at the lowest speed with nobody in
   front of the machine.
3. If a wheel turns the wrong way, switch power off and swap that
   motor's two wires.
4. Adjust `PAN_MIN/PAN_MAX` and `TILT_MIN/TILT_MAX` in the firmware so
   shots stay inside the goal area at your training distance.
5. Raise `MAX_WHEEL_PWM` only after the frame, guards and emergency
   stop have been tested.

## Safety / ደህንነት

- Fit guards around both spinning wheels.
- Keep the goalkeeper and everyone else out of the firing line during
  testing; the keeper stands in goal only during real training.
- Start every session at low speed.
- Never reach into the ball chute while power is on.
- A physical emergency stop must cut motor power even if the Arduino
  freezes.
