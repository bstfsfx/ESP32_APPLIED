#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Create LCD object with I2C address 0x27, 16 columns, 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Wire.begin(21, 22);      // SDA, SCL for ESP32
  lcd.init();              // Initialize LCD
  lcd.backlight();         // Turn on the backlight

  lcd.setCursor(0, 0);     // Set cursor to first column, first row
  lcd.print("Hello World!"); // Print text

  lcd.setCursor(0, 1);     // Set cursor to first column, second row
  lcd.print("I2C Addr: 0x27");
}

void loop() {
  // No loop action needed
}
