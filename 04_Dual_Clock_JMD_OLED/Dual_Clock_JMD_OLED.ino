#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Initialize displays with different I2C buses
Adafruit_SSD1306 displayA(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); // Analog Clock
Adafruit_SSD1306 displayB(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, OLED_RESET); // Digital Clock

// Wi-Fi Credentials
const char* ssid     = "MRT85";
const char* password = "jackychau";

// NTP Client Setup
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 28800, 60000); // Adjust timezone for UTC+8

void setup() {
    Serial.begin(115200);
    
    // Connect to Wi-Fi
    WiFi.begin(ssid, password);
    Serial.print("Connecting to Wi-Fi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
    }
    Serial.println("\nConnected to Wi-Fi!");
    timeClient.begin();

    // Initialize I2C buses
    Wire.begin(21, 22);  // Display A (Primary Wire instance)
    Wire1.begin(17, 16); // Display B (Secondary Wire1 instance)

    // Initialize both displays
    if (!displayA.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("Display A initialization failed!");
        while (true);
    }

    if (!displayB.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("Display B initialization failed!");
        while (true);
    }

    displayA.clearDisplay();
    displayB.clearDisplay();
}

// **Updated Clock Center Position**
#define CLOCK_CENTER_X 64  // Shifted to center horizontally
#define CLOCK_CENTER_Y 32  // Shifted up to fit within display
#define CLOCK_RADIUS 30

void drawClockFace() {
    displayA.fillCircle(CLOCK_CENTER_X, CLOCK_CENTER_Y, CLOCK_RADIUS, WHITE);
    displayA.fillCircle(CLOCK_CENTER_X, CLOCK_CENTER_Y, CLOCK_RADIUS - 2, BLACK);
    
    for (int i = 0; i < 12; i++) { // Hour markers
        float angle = (i * 30 - 90) * PI / 180;  // Rotating counterclockwise
        int x1 = CLOCK_CENTER_X + cos(angle) * (CLOCK_RADIUS - 4);
        int y1 = CLOCK_CENTER_Y + sin(angle) * (CLOCK_RADIUS - 4);
        int x2 = CLOCK_CENTER_X + cos(angle) * CLOCK_RADIUS;
        int y2 = CLOCK_CENTER_Y + sin(angle) * CLOCK_RADIUS;
        displayA.drawLine(x1, y1, x2, y2, WHITE);
    }
}

void drawClockHands(int h, int m, int s) {
    // Convert time values to rotated angles
    float angleH = (((h % 12) * 30 + m * 0.5) - 90) * PI / 180;
    float angleM = ((m * 6) - 90) * PI / 180;
    float angleS = ((s * 6) - 90) * PI / 180;

    // Draw rotated hands using new centered coordinates
    displayA.drawLine(CLOCK_CENTER_X, CLOCK_CENTER_Y, CLOCK_CENTER_X + cos(angleH) * 15, CLOCK_CENTER_Y + sin(angleH) * 15, WHITE); // Hour hand
    displayA.drawLine(CLOCK_CENTER_X, CLOCK_CENTER_Y, CLOCK_CENTER_X + cos(angleM) * 22, CLOCK_CENTER_Y + sin(angleM) * 22, WHITE); // Minute hand
    displayA.drawLine(CLOCK_CENTER_X, CLOCK_CENTER_Y, CLOCK_CENTER_X + cos(angleS) * 25, CLOCK_CENTER_Y + sin(angleS) * 25, WHITE); // Second hand
}

void updateDigitalClock(int h, int m, int s) {
    displayB.clearDisplay();
    displayB.setTextSize(3);
    displayB.setTextColor(WHITE);
    displayB.setCursor(10, 20);
    displayB.printf("%02d:%02d:%02d", h, m, s);
    displayB.display();
}

void loop() {
    timeClient.update();
    int hours = timeClient.getHours();
    int minutes = timeClient.getMinutes();
    int seconds = timeClient.getSeconds();

    // Update rotated, centered analog clock on Display A
    displayA.clearDisplay();
    drawClockFace();
    drawClockHands(hours, minutes, seconds);
    displayA.display();

    // Update digital clock on Display B
    updateDigitalClock(hours, minutes, seconds);

    delay(1000);
}
