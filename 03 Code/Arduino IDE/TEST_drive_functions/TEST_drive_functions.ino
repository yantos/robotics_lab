/*
simple drive test
*/

// left motor
 
const byte lms = 9; // left motor speed = enA
const byte lmf = 7; // left motor forward = in1
const byte lmb = 8; // left motor backward = in2
 
// right motor
 
const byte rms = 11; // right motor speed = enB
const byte rmf = 12; // right motor forward = in3
const byte rmb = 13; // right motor backward = in4

int requestedSpeed = 0;  // positive = forward, negative = backward

// speed encoding consts
const byte leftEncoderPin = 2;
const byte rightEncoderPin = 3;

volatile unsigned long leftTicks = 0;
volatile unsigned long rightTicks = 0;

void countLeftTick() {
  leftTicks++;
}

void countRightTick() {
  rightTicks++;
}

// course correction consts
const float Kp = 1.0;  // PWM adjustment per pulse of speed difference
const bool correctionEnabled = false;  // baseline run: measure only, do not correct
const unsigned long samplePeriod = 100;

unsigned long previousSample = 0;
unsigned long runStarted = 0;
unsigned long runLeftTotal = 0;
unsigned long runRightTotal = 0;

void resetEncoderWindow() {
  noInterrupts();
  leftTicks = 0;
  rightTicks = 0;
  interrupts();
  previousSample = millis();
}

void takeEncoderSnapshot(unsigned long &leftCount, unsigned long &rightCount) {
  noInterrupts();
  leftCount = leftTicks;
  rightCount = rightTicks;
  leftTicks = 0;
  rightTicks = 0;
  interrupts();
}

void logRunTotal(const __FlashStringHelper *recordType) {
  unsigned long leftCount;
  unsigned long rightCount;
  takeEncoderSnapshot(leftCount, rightCount);
  runLeftTotal += leftCount;
  runRightTotal += rightCount;

  int runSpeed = abs(requestedSpeed);
  Serial.print(recordType);
  Serial.print(',');
  Serial.print(millis());
  Serial.print(',');
  Serial.print(millis() - runStarted);
  Serial.print(',');
  Serial.print(requestedSpeed);
  Serial.print(',');
  Serial.print(runLeftTotal);
  Serial.print(',');
  Serial.print(runRightTotal);
  Serial.print(',');
  Serial.print((long)runRightTotal - (long)runLeftTotal);
  Serial.print(",0,");  // applied correction is disabled for this baseline
  Serial.print(runSpeed);
  Serial.print(',');
  Serial.println(runSpeed);
}

// compensate for motor speed differentials
void updateSpeedControl(int requestedSpeed) {
  int direction = (requestedSpeed > 0) ? 1 : -1;
  int baseSpeed = abs(requestedSpeed);

  unsigned long now = millis();
  unsigned long elapsedMs = now - previousSample;
  if (elapsedMs < samplePeriod) return;
  previousSample = now;

    unsigned long leftCount;
    unsigned long rightCount;
    takeEncoderSnapshot(leftCount, rightCount);
    runLeftTotal += leftCount;
    runRightTotal += rightCount;

    long error = (long)rightCount - (long)leftCount;
    int correction = correctionEnabled ? (int)(Kp * error) : 0;

    int leftPWM  = constrain(baseSpeed + correction, 0, 255);
    int rightPWM = constrain(baseSpeed - correction, 0, 255);

    drive(direction * leftPWM, direction * rightPWM);

    // CSV log: one row per encoder sample; keep Serial out of the ISRs.
    Serial.print(F("SAMPLE,"));
    Serial.print(now);
    Serial.print(',');
    Serial.print(elapsedMs);
    Serial.print(',');
    Serial.print(requestedSpeed);
    Serial.print(',');
    Serial.print(leftCount);
    Serial.print(',');
    Serial.print(rightCount);
    Serial.print(',');
    Serial.print(error);
    Serial.print(',');
    Serial.print(correction);
    Serial.print(',');
    Serial.print(leftPWM);
    Serial.print(',');
    Serial.println(rightPWM);
}

// set direction and speed for either motor 
void setMotor(int speed, byte pwmPin, byte forwardPin, byte reversePin)
{
  speed = constrain(speed, -255, 255);
  analogWrite(pwmPin, 0);  // disable bridge before changing direction

  if (speed > 0) {
    digitalWrite(forwardPin, HIGH);
    digitalWrite(reversePin, LOW);
  } else if (speed < 0) {
    digitalWrite(forwardPin, LOW);
    digitalWrite(reversePin, HIGH);
  } else {
    digitalWrite(forwardPin, LOW);
    digitalWrite(reversePin, LOW);
  }

  analogWrite(pwmPin, abs(speed));  // PWM must be 0–255
}

void drive(int leftSpeed, int rightSpeed)
{
  setMotor(leftSpeed, lms, lmf, lmb);
  setMotor(rightSpeed, rms, rmf, rmb);
}

// helper functions for road test
void moveForward(int speed) {
  requestedSpeed = constrain(speed, 0, 255);
  runLeftTotal = 0;
  runRightTotal = 0;
  runStarted = millis();
  resetEncoderWindow();
  drive(requestedSpeed, requestedSpeed);
}

void moveBackward(int speed) {
  requestedSpeed = -constrain(speed, 0, 255);
  runLeftTotal = 0;
  runRightTotal = 0;
  runStarted = millis();
  resetEncoderWindow();
  drive(requestedSpeed, requestedSpeed);
}

void stopMotors() {
  requestedSpeed = 0;
  drive(0, 0);
}

/* void spinLeft(int speed) {
  drive(-speed, speed);
}

void spinRight(int speed) {
  drive(speed, -speed);
} */

void brakeMotors() {
  requestedSpeed = 0;
  // Briefly disable both bridges before changing direction inputs
  digitalWrite(lms, LOW);
  digitalWrite(rms, LOW);

  // Equal inputs request the L298N's fast-stop mode
  digitalWrite(lmf, LOW);
  digitalWrite(lmb, LOW);
  digitalWrite(rmf, LOW);
  digitalWrite(rmb, LOW);

  // Re-enable both bridges to brake
  digitalWrite(lms, HIGH);
  digitalWrite(rms, HIGH);
}

enum TestPhase {
  FORWARD_RUN,
  BRAKE_PAUSE_1,
  REVERSE_RUN,
  BRAKE_PAUSE_2,
  DONE
};

void enterPhase(TestPhase next, unsigned long now);

TestPhase phase;
unsigned long phaseStarted;
bool testStarted = false;

void enterPhase(TestPhase next, unsigned long now) {
  phase = next;
  phaseStarted = now;

  switch (phase) {
    case FORWARD_RUN:     moveForward(100);  break;
    case BRAKE_PAUSE_1:   brakeMotors();     break;
    case REVERSE_RUN:     moveBackward(100); break;
    case BRAKE_PAUSE_2:   brakeMotors();     break;
    case DONE:            break;
  }
}

void testRoutine() {
  unsigned long now = millis();

  if (!testStarted) {
    testStarted = true;
    enterPhase(FORWARD_RUN, now);
    return;
  }

  switch (phase) {
    case FORWARD_RUN:
      if (now - phaseStarted >= 2000) {
        logRunTotal(F("FORWARD_TOTAL"));
        enterPhase(BRAKE_PAUSE_1, now);
      }
      break;

    case BRAKE_PAUSE_1:
      if (now - phaseStarted >= 500) enterPhase(REVERSE_RUN, now);
      break;

    case REVERSE_RUN:
      if (now - phaseStarted >= 2000) {
        logRunTotal(F("REVERSE_TOTAL"));
        enterPhase(BRAKE_PAUSE_2, now);
      }
      break;

    case BRAKE_PAUSE_2:
      if (now - phaseStarted >= 500) {
        enterPhase(DONE, now);
      }
      break;
    case DONE:
      break;
  }
}
 
void setup() 
{
  Serial.begin(115200);
  Serial.println(F("record,time_ms,elapsed_ms,requested_speed,left_ticks,right_ticks,error,correction,left_pwm,right_pwm"));

  pinMode(lms, OUTPUT);
  pinMode(lmf, OUTPUT);
  pinMode(lmb, OUTPUT);
  pinMode(rms, OUTPUT);
  pinMode(rmb, OUTPUT);
  pinMode(rmf, OUTPUT);

  pinMode(leftEncoderPin, INPUT);
  pinMode(rightEncoderPin, INPUT);

  attachInterrupt(digitalPinToInterrupt(leftEncoderPin), countLeftTick, RISING);
  attachInterrupt(digitalPinToInterrupt(rightEncoderPin), countRightTick, RISING);

  
} 
 
void loop() {

  testRoutine();
  if (requestedSpeed != 0) {
    updateSpeedControl(requestedSpeed);
  }
}
