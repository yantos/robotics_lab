#include <SoftwareSerial.h>

SoftwareSerial BT(4, 5);  // Uno RX, TX

void setup() {
  Serial.begin(115200);
  BT.begin(9600);
}

void loop() {
  BT.print("AT");         // No line ending
  delay(300);
  while (BT.available()) {
    Serial.write(BT.read());
  }
  Serial.println();
  delay(1700);            // Send no faster than once per second
}