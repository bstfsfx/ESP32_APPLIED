#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Wi-Fi Credentials
const char* ssid     = "MRT85";
const char* password = "jackychau";

// NTP Client Setup
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 28800, 60000); // Adjust timezone offset (e.g., 28800 for UTC+8)

void setup() {
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    Serial.print("Connecting to Wi-Fi...");
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
    }

    Serial.println("\nConnected to Wi-Fi!");
    timeClient.begin();
    
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 allocation failed");
        for (;;);
    }

    display.clearDisplay();
}

void drawClockFace() {
    display.fillCircle(64, 32, 30, WHITE);
    display.fillCircle(64, 32, 28, BLACK);
    
    for (int i = 0; i < 12; i++) { // Drawing hour marks
        float angle = i * 30 * PI / 180;
        int x1 = 64 + cos(angle) * 26;
        int y1 = 32 + sin(angle) * 26;
        int x2 = 64 + cos(angle) * 30;
        int y2 = 32 + sin(angle) * 30;
        display.drawLine(x1, y1, x2, y2, WHITE);
    }
}

void drawClockHands(int h, int m, int s) {
    float angleH = ((h % 12) * 30 + m * 0.5) * PI / 180;
    float angleM = (m * 6) * PI / 180;
    float angleS = (s * 6) * PI / 180;

    display.drawLine(64, 32, 64 + cos(angleH) * 15, 32 + sin(angleH) * 15, WHITE);
    display.drawLine(64, 32, 64 + cos(angleM) * 22, 32 + sin(angleM) * 22, WHITE);
    display.drawLine(64, 32, 64 + cos(angleS) * 25, 32 + sin(angleS) * 25, WHITE);
}

void loop() {
    timeClient.update();
    int hours = timeClient.getHours();
    int minutes = timeClient.getMinutes();
    int seconds = timeClient.getSeconds();

    display.clearDisplay();
    drawClockFace();
    drawClockHands(hours, minutes, seconds);
    display.display();

    delay(1000);
}
