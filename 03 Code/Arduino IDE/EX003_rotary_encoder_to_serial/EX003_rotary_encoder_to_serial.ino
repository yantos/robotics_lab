const byte SENSOR_PIN = 2;  // Uno interrupt pin
const byte ENA = 9;          // L298N enable; remove ENA jumper
const byte IN1 = 7;
const byte IN2 = 8;

const byte PULSES_PER_REV = 20;  // Twenty holes in the flywheel

volatile unsigned long pulseCount = 0;
unsigned long lastReport = 0;

void countPulse() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);

  pinMode(SENSOR_PIN, INPUT_PULLUP);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Start with the motor disabled.
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), countPulse, FALLING);

  Serial.println("Starting motor in 2 seconds...");
  delay(2000);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);

  lastReport = millis();
  Serial.println("Elapsed_ms, pulses, RPM");
}

void loop() {
  unsigned long now = millis();
  unsigned long elapsed = now - lastReport;

  if (elapsed >= 1000) {
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float rpm = pulses * 60000.0 /
                (PULSES_PER_REV * elapsed);

    Serial.print(now);
    Serial.print(", ");
    Serial.print(pulses);
    Serial.print(", ");
    Serial.println(rpm, 1);

    lastReport = now;
  }
}
