
const byte SENSOR_PIN_L = 2;
const byte SENSOR_PIN_R = 3;

// Left motor
const byte ENA = 9;
const byte IN1 = 7;
const byte IN2 = 8;

// Right motor
const byte ENB = 11;
const byte IN3 = 12;
const byte IN4 = 13;

const byte PULSES_PER_REV = 20;

// Separate counters for each encoder
volatile unsigned long pulseCountL = 0;
volatile unsigned long pulseCountR = 0;

unsigned long lastReport = 0;

// Separate interrupt service routines
void countPulseL() {
  pulseCountL++;
}

void countPulseR() {
  pulseCountR++;
}

void setup() {
  Serial.begin(115200);

  pinMode(SENSOR_PIN_L, INPUT_PULLUP);
  pinMode(SENSOR_PIN_R, INPUT_PULLUP);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Both motors initially stopped
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  // Attach each encoder to its own ISR
  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN_L),countPulseL,FALLING);

  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN_R),countPulseR,FALLING);

  Serial.println("Starting both motor L in 2 seconds and motor R in 3 seconds...");
  delay(2000);

  // Both motors forward (electrically)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Full speed
  analogWrite(ENA, 150); // L motor
  //delay(1000);
  analogWrite(ENB, 150); // R motor

  lastReport = millis();

  Serial.println("Elapsed_ms, Pulses_L, RPM_L, Pulses_R, RPM_R");
}

void loop() {
  unsigned long now = millis();
  unsigned long elapsed = now - lastReport;

  if (elapsed >= 1000) {

    // Atomically copy and reset both counters
    noInterrupts();

    unsigned long pulsesL = pulseCountL;
    unsigned long pulsesR = pulseCountR;

    pulseCountL = 0;
    pulseCountR = 0;

    interrupts();

    float rpmL = pulsesL * 60000.0 /
                 (PULSES_PER_REV * elapsed);

    float rpmR = pulsesR * 60000.0 /
                 (PULSES_PER_REV * elapsed);

    Serial.print(now);
    Serial.print(", ");
    Serial.print(pulsesL);
    Serial.print(", ");
    Serial.print(rpmL, 1);
    Serial.print(", ");
    Serial.print(pulsesR);
    Serial.print(", ");
    Serial.println(rpmR, 1);

    lastReport = now;
  }
}
