#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* ssid = "MRT85";
const char* password = "jackychau";

// LCD: 0x27 is common address. Change to 0x3F if needed.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// API endpoint
const char* apiURL = "https://open.er-api.com/v6/latest/USD";

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected");
  delay(1000);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(apiURL);

    int httpCode = http.GET();
    if (httpCode == 200) {
      String payload = http.getString();
      Serial.println(payload);

      StaticJsonDocument<1024> doc;
      DeserializationError error = deserializeJson(doc, payload);

      if (!error) {
        float rate = doc["rates"]["TWD"];
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("USD -> TWD");
        lcd.setCursor(0, 1);
        lcd.print("Rate: ");
        lcd.print(rate, 2);
      } else {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("JSON Parse Error");
        Serial.println("JSON parse failed");
      }
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("HTTP Error:");
      lcd.setCursor(0, 1);
      lcd.print(httpCode);
    }

    http.end();
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi lost");
  }

  delay(300000); // 5 minutes
}
