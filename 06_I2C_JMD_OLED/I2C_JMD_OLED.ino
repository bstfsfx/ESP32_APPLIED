#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED display width and height
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Reset pin not used with I2C, set to -1
#define OLED_RESET     -1

// Create display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  
  // Initialize the OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // 0x3C is the default I2C address
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  
  // Clear the buffer
  display.clearDisplay();

  // Display initial text
  display.setTextSize(2);             // Text size 2 (scaling)
  display.setTextColor(SSD1306_WHITE);// Text color white
  display.setCursor(0, 0);            // Start at top-left corner
  display.println(F("Hello"));
  display.println(F("ESP32 +"));
  display.println(F("JMD0.96C"));
  display.display();                  // Show on screen
}

void loop() {
  // You can add code here to update the display dynamically
}
