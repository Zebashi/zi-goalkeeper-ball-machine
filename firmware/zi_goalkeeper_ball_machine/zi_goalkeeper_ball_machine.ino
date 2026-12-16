/*
  Zi Goalkeeper Ball Machine
  --------------------------
  Controller firmware for a two-wheel automatic soccer ball shooting
  machine for goalkeeper training.

  Board: Arduino Uno / Nano (5 V logic)
  Motors: two DC motors through PWM + DIR motor drivers
          (for example Cytron MD10C, or a BTS7960 wired for one direction)
  Servos: ball feeder + pan (left/right) + tilt (up/down)

  SAFETY
  - This firmware cannot make an unsafe machine safe. Fit wheel guards,
    a physical emergency-stop switch that cuts motor power, and keep
    people out of the firing line.
  - Test first with the wheels removed, then at the lowest speed.
  - Never reach into the ball chute while the machine is powered.

  Controls
  - START button (D2): start a training session
  - STOP button  (D3): stop immediately
  - MODE switch  (D4): OFF = fixed centre shots, ON = random shots
  - SPEED knob   (A0): wheel speed
  - INTERVAL knob(A1): seconds between shots (3-10 s)

  Serial commands (9600 baud): START, STOP, STATUS
*/

#include <Servo.h>

// ---------------- Pin map (change here to match your wiring) ----------------
const uint8_t PIN_LEFT_PWM   = 5;
const uint8_t PIN_LEFT_DIR   = 7;
const uint8_t PIN_RIGHT_PWM  = 6;
const uint8_t PIN_RIGHT_DIR  = 8;

const uint8_t PIN_FEEDER_SERVO = 9;
const uint8_t PIN_PAN_SERVO    = 10;
const uint8_t PIN_TILT_SERVO   = 11;

const uint8_t PIN_START_BUTTON = 2;   // to GND, uses internal pull-up
const uint8_t PIN_STOP_BUTTON  = 3;   // to GND, uses internal pull-up
const uint8_t PIN_MODE_SWITCH  = 4;   // to GND = random mode
const uint8_t PIN_SPEED_POT    = A0;
const uint8_t PIN_INTERVAL_POT = A1;
const uint8_t PIN_BUZZER       = A2;
const uint8_t PIN_STATUS_LED   = 12;

// ---------------- Machine limits (calibrate for your build) ------------------
const int MIN_WHEEL_PWM = 90;    // below this most wheels will not spin well
const int MAX_WHEEL_PWM = 220;   // hard cap; raise only after safe testing
const int MAX_CURVE_OFFSET = 15; // left/right speed difference for curve shots

const int PAN_MIN = 60;          // left limit, degrees
const int PAN_MAX = 120;         // right limit, degrees
const int TILT_MIN = 70;         // low shot limit, degrees
const int TILT_MAX = 110;        // high shot limit, degrees

const int FEEDER_REST_ANGLE = 20;
const int FEEDER_PUSH_ANGLE = 110;

const unsigned long SPIN_UP_MS = 3000;   // wheel spin-up before first shot
const unsigned long AIM_MS = 700;        // time for pan/tilt to move
const unsigned long FEED_PUSH_MS = 450;  // feeder pushes one ball
const unsigned long FEED_RETURN_MS = 450;
const unsigned long MIN_INTERVAL_MS = 3000;
const unsigned long MAX_INTERVAL_MS = 10000;

// ---------------- State ------------------------------------------------------
enum MachineState {
  STATE_IDLE,
  STATE_SPIN_UP,
  STATE_AIM,
  STATE_FEED_PUSH,
  STATE_FEED_RETURN,
  STATE_WAIT_NEXT
};

Servo feederServo;
Servo panServo;
Servo tiltServo;

MachineState state = STATE_IDLE;
unsigned long stateStartedAt = 0;
unsigned long lastShotAt = 0;
unsigned long shotCount = 0;

int currentLeftPwm = 0;
int currentRightPwm = 0;
int targetLeftPwm = 0;
int targetRightPwm = 0;

bool lastStartPressed = false;
bool lastStopPressed = false;

void setState(MachineState next) {
  state = next;
  stateStartedAt = millis();
}

bool buttonPressed(uint8_t pin) {
  return digitalRead(pin) == LOW;  // buttons wire the pin to GND
}

bool randomMode() {
  return digitalRead(PIN_MODE_SWITCH) == LOW;
}

int readSpeedPwm() {
  int raw = analogRead(PIN_SPEED_POT);
  return map(raw, 0, 1023, MIN_WHEEL_PWM, MAX_WHEEL_PWM);
}

unsigned long readIntervalMs() {
  int raw = analogRead(PIN_INTERVAL_POT);
  return map(raw, 0, 1023, (long)MIN_INTERVAL_MS, (long)MAX_INTERVAL_MS);
}

void beep(unsigned int ms) {
  digitalWrite(PIN_BUZZER, HIGH);
  delay(ms);
  digitalWrite(PIN_BUZZER, LOW);
}

void applyMotors() {
  // Both wheels turn "forward"; if a wheel spins the wrong way on your
  // build, swap that motor's two wires (power off first) or flip its DIR pin.
  digitalWrite(PIN_LEFT_DIR, HIGH);
  digitalWrite(PIN_RIGHT_DIR, HIGH);
  analogWrite(PIN_LEFT_PWM, currentLeftPwm);
  analogWrite(PIN_RIGHT_PWM, currentRightPwm);
}

// Ramp wheel speed gently instead of jumping straight to full power.
void rampMotorsTowardTarget() {
  const int STEP = 2;
  if (currentLeftPwm < targetLeftPwm) currentLeftPwm = min(currentLeftPwm + STEP, targetLeftPwm);
  if (currentLeftPwm > targetLeftPwm) currentLeftPwm = max(currentLeftPwm - STEP, targetLeftPwm);
  if (currentRightPwm < targetRightPwm) currentRightPwm = min(currentRightPwm + STEP, targetRightPwm);
  if (currentRightPwm > targetRightPwm) currentRightPwm = max(currentRightPwm - STEP, targetRightPwm);
  applyMotors();
}

void planNextShot() {
  int baseSpeed = readSpeedPwm();
  int curve = 0;
  int pan = 90;
  int tilt = 90;

  if (randomMode()) {
    pan = random(PAN_MIN, PAN_MAX + 1);
    tilt = random(TILT_MIN, TILT_MAX + 1);
    curve = random(-MAX_CURVE_OFFSET, MAX_CURVE_OFFSET + 1);
  }

  panServo.write(pan);
  tiltServo.write(tilt);
  targetLeftPwm = constrain(baseSpeed + curve, 0, MAX_WHEEL_PWM);
  targetRightPwm = constrain(baseSpeed - curve, 0, MAX_WHEEL_PWM);

  Serial.print(F("Shot planned: pan="));
  Serial.print(pan);
  Serial.print(F(" tilt="));
  Serial.print(tilt);
  Serial.print(F(" leftPWM="));
  Serial.print(targetLeftPwm);
  Serial.print(F(" rightPWM="));
  Serial.println(targetRightPwm);
}

void startSession() {
  if (state != STATE_IDLE) return;
  shotCount = 0;
  planNextShot();
  beep(120);
  delay(120);
  beep(120);
  setState(STATE_SPIN_UP);
  Serial.println(F("Session started. Wheels spinning up..."));
}

void stopSession(const char *reason) {
  targetLeftPwm = 0;
  targetRightPwm = 0;
  currentLeftPwm = 0;
  currentRightPwm = 0;
  applyMotors();
  feederServo.write(FEEDER_REST_ANGLE);
  digitalWrite(PIN_STATUS_LED, LOW);
  setState(STATE_IDLE);
  Serial.print(F("Stopped: "));
  Serial.println(reason);
}

void printStatus() {
  Serial.print(F("State="));
  Serial.print((int)state);
  Serial.print(F(" shots="));
  Serial.print(shotCount);
  Serial.print(F(" mode="));
  Serial.print(randomMode() ? F("random") : F("fixed"));
  Serial.print(F(" speedPWM="));
  Serial.print(readSpeedPwm());
  Serial.print(F(" intervalMs="));
  Serial.println(readIntervalMs());
}

void handleSerial() {
  if (!Serial.available()) return;
  String command = Serial.readStringUntil('\n');
  command.trim();
  command.toUpperCase();
  if (command == "START") startSession();
  else if (command == "STOP") stopSession("serial command");
  else if (command == "STATUS") printStatus();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_LEFT_PWM, OUTPUT);
  pinMode(PIN_LEFT_DIR, OUTPUT);
  pinMode(PIN_RIGHT_PWM, OUTPUT);
  pinMode(PIN_RIGHT_DIR, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_STATUS_LED, OUTPUT);
  pinMode(PIN_START_BUTTON, INPUT_PULLUP);
  pinMode(PIN_STOP_BUTTON, INPUT_PULLUP);
  pinMode(PIN_MODE_SWITCH, INPUT_PULLUP);

  feederServo.attach(PIN_FEEDER_SERVO);
  panServo.attach(PIN_PAN_SERVO);
  tiltServo.attach(PIN_TILT_SERVO);
  feederServo.write(FEEDER_REST_ANGLE);
  panServo.write(90);
  tiltServo.write(90);

  randomSeed(analogRead(A5));  // unconnected pin gives a varying seed
  applyMotors();

  Serial.println(F("Zi Goalkeeper Ball Machine ready."));
  Serial.println(F("Press START, or send START / STOP / STATUS."));
}

void loop() {
  handleSerial();

  bool startPressed = buttonPressed(PIN_START_BUTTON);
  bool stopPressed = buttonPressed(PIN_STOP_BUTTON);

  if (stopPressed && !lastStopPressed) stopSession("STOP button");
  if (startPressed && !lastStartPressed) startSession();
  lastStartPressed = startPressed;
  lastStopPressed = stopPressed;

  unsigned long now = millis();
  unsigned long inState = now - stateStartedAt;

  switch (state) {
    case STATE_IDLE:
      digitalWrite(PIN_STATUS_LED, LOW);
      break;

    case STATE_SPIN_UP:
      digitalWrite(PIN_STATUS_LED, HIGH);
      rampMotorsTowardTarget();
      if (inState >= SPIN_UP_MS) {
        beep(200);  // warning: first shot is coming
        setState(STATE_AIM);
      }
      break;

    case STATE_AIM:
      rampMotorsTowardTarget();
      if (inState >= AIM_MS) {
        feederServo.write(FEEDER_PUSH_ANGLE);
        setState(STATE_FEED_PUSH);
      }
      break;

    case STATE_FEED_PUSH:
      rampMotorsTowardTarget();
      if (inState >= FEED_PUSH_MS) {
        feederServo.write(FEEDER_REST_ANGLE);
        shotCount++;
        lastShotAt = now;
        Serial.print(F("Shot fired. Total: "));
        Serial.println(shotCount);
        setState(STATE_FEED_RETURN);
      }
      break;

    case STATE_FEED_RETURN:
      rampMotorsTowardTarget();
      if (inState >= FEED_RETURN_MS) {
        planNextShot();  // aim at the next target while waiting
        setState(STATE_WAIT_NEXT);
      }
      break;

    case STATE_WAIT_NEXT:
      rampMotorsTowardTarget();
      if (now - lastShotAt >= readIntervalMs()) {
        beep(150);  // warning before every shot
        setState(STATE_AIM);
      }
      break;
  }

  delay(10);  // simple loop pacing for button and ramp handling
}
