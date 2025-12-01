void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT); // Onboard LED on many ESP32 boards
  Serial.println("✅ ESP32 is alive and blinking!");
}

void loop() {
  digitalWrite(2, HIGH);
  delay(500);
  digitalWrite(2, LOW);
  delay(500);
}
