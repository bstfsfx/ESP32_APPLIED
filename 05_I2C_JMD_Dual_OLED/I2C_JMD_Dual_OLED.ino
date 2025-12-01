#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Default I2C bus on GPIO 21 (SDA), GPIO 22 (SCL)
TwoWire I2Cone = TwoWire(0);

// Second I2C bus on GPIO 17 (SDA), GPIO 16 (SCL)
TwoWire I2Ctwo = TwoWire(1);

// Display objects on different I2C buses
Adafruit_SSD1306 displayA(SCREEN_WIDTH, SCREEN_HEIGHT, &I2Cone, OLED_RESET);
Adafruit_SSD1306 displayB(SCREEN_WIDTH, SCREEN_HEIGHT, &I2Ctwo, OLED_RESET);

void setup() {
  Serial.begin(115200);

  // Init first I2C bus
  I2Cone.begin(21, 22);
  // Init second I2C bus
  I2Ctwo.begin(17, 16);

  // Initialize Display A on I2Cone, address 0x3C
  if (!displayA.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Display A failed"));
    while (1);
  }

  // Initialize Display B on I2Ctwo, address 0x3C
  if (!displayB.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Display B failed"));
    while (1);
  }

  displayA.clearDisplay();
  displayB.clearDisplay();

  displayA.setTextSize(2);
  displayA.setTextColor(SSD1306_WHITE);
  displayA.setCursor(0, 0);
  displayA.println("Display A");
  displayA.display();

  displayB.setTextSize(2);
  displayB.setTextColor(SSD1306_WHITE);
  displayB.setCursor(0, 0);
  displayB.println("Display B");
  displayB.display();
}

void loop() {
  // Your loop code here
}
