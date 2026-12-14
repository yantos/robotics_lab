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
const int baseSpeed = 150;
const float Kp = 1.0;  // PWM adjustment per pulse of speed difference
const unsigned long samplePeriod = 100;

unsigned long previousSample = 0;


// compensate for motor speed differentials
void updateSpeedControl(int baseSpeed){
  static unsigned long previousSample = 0;

  unsigned long now = millis();
  if (now - previousSample < 100) return;
  previousSample = now;

    unsigned long leftCount;
    unsigned long rightCount;

    noInterrupts();
    leftCount = leftTicks;
    rightCount = rightTicks;
    leftTicks = 0;
    rightTicks = 0;
    interrupts();

    long error = (long)rightCount - (long)leftCount;
    int correction = (int)(Kp * error);

    int leftCommand = constrain(baseSpeed + correction, 0, 255);
    int rightCommand = constrain(baseSpeed - correction, 0, 255);

    drive(leftCommand, rightCommand);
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
  updateSpeedControl(speed);
}

void moveBackward(int speed) {
  updateSpeedControl(-speed);
}

void spinLeft(int speed) {
  drive(-speed, speed);
}

void spinRight(int speed) {
  drive(speed, -speed);
}

void stopMotors() {
  drive(0, 0); // motors coast to a stop
}

void brakeMotors() {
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




void test_routine(){
  moveForward(150);
  delay(1000);
  brakeMotors();
  delay(500);

  moveBackward(150);
  delay(1000);
  brakeMotors();
  delay(500);

  spinLeft(150);
  delay(1000);
  brakeMotors();
  delay(500);

  spinRight(150);
  delay(1000);
  brakeMotors();
  delay(2000);

}
 
 
void setup() 
{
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

  test_routine();
} 
 
 
void loop() {

}
