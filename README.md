# Zi Goalkeeper Ball Machine

ለበረኛ ማሰልጠኛ የሚውል አውቶማቲክ ካስ የሚመታ ማሽን የቁጥጥር ፕሮግራም።

Controller program for an automatic soccer ball shooting machine for
goalkeeper training. Two spinning wheels shoot the ball; a feeder servo
loads one ball at a time; pan and tilt servos aim each shot.

## What it does / ምን ያደርጋል

- **Fixed mode:** repeated centre shots for basic catching practice.
- **Random mode:** each shot goes to a random side and height, with a
  small left/right wheel-speed difference for curved balls, so the
  goalkeeper must react like in a real match.
- **Speed knob:** controls wheel speed (hard-capped in firmware).
- **Interval knob:** 3-10 seconds between shots.
- **Warning beep** before every shot, gentle wheel spin-up, and a STOP
  button that cuts the motors immediately.

## Files / ፋይሎች

- `firmware/zi_goalkeeper_ball_machine/zi_goalkeeper_ball_machine.ino` —
  Arduino Uno/Nano firmware. Open it in the Arduino IDE and upload.
- `docs/parts-and-wiring.md` — parts list, wiring table, calibration
  and safety notes.
- `tools/simulate_shots.py` — preview a training session on a computer
  before building the machine:

```bash
python3 tools/simulate_shots.py --shots 20
python3 tools/simulate_shots.py --self-test
```

## Quick start / መጀመር

1. Build the frame with two guarded spinning wheels and two DC motors.
2. Wire the Arduino, motor drivers, servos, buttons and knobs as in
   `docs/parts-and-wiring.md`.
3. Upload the firmware with the Arduino IDE (board: Arduino Uno/Nano).
4. Test with the wheels removed, then at the lowest speed.
5. Press START. Use the mode switch for fixed or random shots, and
   STOP to end the session at any time.

Serial commands at 9600 baud: `START`, `STOP`, `STATUS`.

## Safety first / መጀመሪያ ደህንነት

This program controls the machine; it does not replace wheel guards, a
physical emergency-stop switch that cuts motor power, or careful
testing at low speed. Keep people out of the firing line during tests
and never reach into the ball chute while power is on.
