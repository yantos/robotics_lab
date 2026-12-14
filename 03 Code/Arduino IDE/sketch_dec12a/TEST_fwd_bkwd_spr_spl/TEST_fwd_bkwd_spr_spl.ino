
/*  
  Robot Car with Speed Sensor Demonstration
  RobotCarSpeedSensorDemo.ino
  Demonstrates use of Hardware Interrupts
  to control motors on Robot Car
  
  DroneBot Workshop 2017
  http://dronebotworkshop.com

*/
 
// Constants for Interrupt Pins
// Change values if not using Arduino Uno

const byte MOTOR_L = 2;  // Motor 1 Interrupt Pin - INT 0 - Left Motor
const byte MOTOR_R = 3;  // Motor 2 Interrupt Pin - INT 1 - Right Motor

 
// Constants
const float stepcount = 20.00;  // 20 Slots in disk, change if different
const float wheeldiameter = 6.30; // Wheel diameter in cm
const float circumference = 19.782; // Calculate wheel circumference in cm (diameter * 3.14)
const float cm_step = 0.9891;  // CM per Step
 
// Integers for pulse counters
volatile int counter_L = 0;
volatile int counter_R = 0;
 
 
// Motor A
 
int enA = 9;
int in1 = 7;
int in2 = 8;
 
// Motor B
 
int enB = 11;
int in3 = 12;
int in4 = 13;
 
// Interrupt Service Routines
 
// Motor A pulse count ISR
void ISR_countL()  
{
  counter_L++;  // increment Motor A counter value
} 
 
// Motor B pulse count ISR
void ISR_countR()  
{
  counter_R++;  // increment Motor B counter value
}
 
// Function to convert from centimeters to steps
int CMtoSteps(float cm) {
 
  int result;  // Final calculation result
  float f_result = cm / cm_step;  // Calculate result as a float
  result = (int) f_result; // Convert to an integer (note this is NOT rounded)

  return result;  // End and return result
 
}
 
// Function to Move Forward
void MoveReverse(int steps, int mspeed) 
{
   counter_L = 0;  //  reset counter A to zero
   counter_R = 0;  //  reset counter B to zero
   
   // Set Motor A forward
   digitalWrite(in1, HIGH);
   digitalWrite(in2, LOW);
 
   // Set Motor B forward
   digitalWrite(in3, HIGH);
   digitalWrite(in4, LOW);
   
   // Go forward until step value is reached
   while (steps > counter_L && steps > counter_R) {
   
    if (steps > counter_L) {
    analogWrite(enA, mspeed);
    } else {
    analogWrite(enA, 0);
    }
    if (steps > counter_R) {
    analogWrite(enB, mspeed);
    } else {
    analogWrite(enB, 0);
    }
   }
    
  // Stop when done
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  counter_L = 0;  //  reset counter A to zero
  counter_R = 0;  //  reset counter B to zero 
 
}
 
// Function to Move in Reverse
void MoveForward(int steps, int mspeed) 
{
   counter_L = 0;  //  reset counter A to zero
   counter_R = 0;  //  reset counter B to zero
   
   // Set Motor A reverse
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
 
  // Set Motor B reverse
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
   
   // Go in reverse until step value is reached
   while (steps > counter_L && steps > counter_R) {
   
    if (steps > counter_L) {
    analogWrite(enA, mspeed);
    } else {
    analogWrite(enA, 0);
    }
    if (steps > counter_R) {
    analogWrite(enB, mspeed);
    } else {
    analogWrite(enB, 0);
    }
    }
    
  // Stop when done
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  counter_L = 0;  //  reset counter A to zero
  counter_R = 0;  //  reset counter B to zero 
 
}
 
// Function to Spin Right
void SpinRight(int steps, int mspeed) 
{
   counter_L = 0;  //  reset counter A to zero
   counter_R = 0;  //  reset counter B to zero
   
   // Set Motor A reverse
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
 
  // Set Motor B forward
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
   
   // Go until step value is reached
   while (steps > counter_L && steps > counter_R) {
   
    if (steps > counter_L) {
    analogWrite(enA, mspeed);
    } else {
    analogWrite(enA, 0);
    }
    if (steps > counter_R) {
    analogWrite(enB, mspeed);
    } else {
    analogWrite(enB, 0);
    }
   }
    
  // Stop when done
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  counter_L = 0;  //  reset counter A to zero
  counter_R = 0;  //  reset counter B to zero 
 
}
 
// Function to Spin Left
void SpinLeft(int steps, int mspeed) 
{
   counter_L = 0;  //  reset counter A to zero
   counter_R = 0;  //  reset counter B to zero
   
   // Set Motor A forward
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
 
  // Set Motor B reverse
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
   
   // Go until step value is reached
   while (steps > counter_L && steps > counter_R) {
   
    if (steps > counter_L) {
    analogWrite(enA, mspeed);
    } else {
    analogWrite(enA, 0);
    }
    if (steps > counter_R) {
    analogWrite(enB, mspeed);
    } else {
    analogWrite(enB, 0);
    }
  }
    
  // Stop when done
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  counter_L = 0;  //  reset counter A to zero
  counter_R = 0;  //  reset counter B to zero 
 
}
 
void setup() 
{
  // Attach the Interrupts to their ISR's
  attachInterrupt(digitalPinToInterrupt (MOTOR_L), ISR_countL, RISING);  // Increase counter A when speed sensor pin goes High
  attachInterrupt(digitalPinToInterrupt (MOTOR_R), ISR_countR, RISING);  // Increase counter B when speed sensor pin goes High
  
  // Test Motor Movement  - Experiment with your own sequences here  
  
  MoveForward(1000, 250);  // Forward half a metre at 255 speed
  delay(1000);  // Wait one second
  /* MoveReverse(CMtoSteps(25), 200);  // Reverse 25.4 cm at 200 speed
  delay(1000);  // Wait one second
  SpinRight(40, 250);  // Spin right 20 steps at 255 speed
  delay(1000);  // Wait one second
  SpinLeft(60, 175);  // Spin left 60 steps at 175 speed
  delay(1000);  // Wait one second
  MoveForward(1, 250);  // Forward 1 step at 255 speed*/
  
} 
 
 
void loop()
{
  // Put whatever you want here!
 
  
}
