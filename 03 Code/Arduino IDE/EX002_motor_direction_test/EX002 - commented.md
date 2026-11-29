```C++

// ==================================================
// ROBOTICS EXPERIMENT 01
// Controlling a DC motor using an Arduino Uno R3
// and an L298N dual H-bridge motor driver.
// ==================================================
//
// --- PIN ASSIGNMENTS ---
//
// const int declares an integer constant.
// These values identify Arduino pin numbers,
// not voltages. They cannot change during execution.

const int ENA = 9; // Enable channel A (PWM-capable pin)
const int IN1 = 7; // Direction control input 1
const int IN2 = 8; // Direction control input 2


// --- INITIALISATION ---
//
// setup() runs once when the Arduino starts
// or is reset.

void setup() {

  // Configure the three Arduino pins as outputs,
  // allowing them to send signals to the L298N.

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // digitalWrite() sets the voltage of a digital pin:
  // HIGH = approximately 5V (logic 1)
  // LOW  = approximately 0V (logic 0)

  // Initially disable the motor for safety.

  digitalWrite(ENA, LOW);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}


// --- MAIN PROGRAM ---
//
// loop() repeats continuously after setup().
//

void loop() {

  // 1. FORWARD ROTATION
  //
  // IN1 HIGH and IN2 LOW establish one direction.
  // ENA HIGH enables the H-bridge.

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(ENA, HIGH);

  // delay() pauses program execution.
  // Its argument is in milliseconds.
  // 3000 milliseconds = 3 seconds.
  // During the final experiment, the motor was run for 7 seconds, and paused for 4 seconds, to allow measurements to be taken between startup spikes and coasting dips.

  delay(3000);


  // 2. COAST TO A STOP
  //
  // ENA LOW disables the H-bridge.
  // The motor is no longer actively driven.
  // Allow 2 seconds for rotation to stop.

  digitalWrite(ENA, LOW);
  delay(2000);


  // 3. REVERSE ROTATION
  //
  // Swap the logic states of IN1 and IN2.
  // This reverses the polarity across the motor.
  // Re-enable the H-bridge using ENA.

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(ENA, HIGH);
  delay(3000);


  // 4. COAST TO A STOP AGAIN

  digitalWrite(ENA, LOW);
  delay(2000);

  // End of loop. Arduino returns to step 1.
}


```
