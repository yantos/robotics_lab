
const int sensorL = 2;
const int sensorR = 3;

void setup() {
    Serial.begin(9600);

    pinMode(sensorL, INPUT);
    pinMode(sensorR, INPUT);
}

void loop() {
    Serial.print("L: ");
    Serial.print(digitalRead(sensorL));

    Serial.print(" | R: ");
    Serial.println(digitalRead(sensorR));

    delay(200);
}
