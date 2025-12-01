#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* ssid = "MRT85";
const char* password = "jackychau";

// LCD: 0x27 is the typical I2C address, 16x2 LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// CoinGecko API
const char* apiURL = "https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd";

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
  lcd.print("WiFi connected");
  delay(1000);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(apiURL);  // HTTPS request

    int httpCode = http.GET();
    if (httpCode == 200) {
      String payload = http.getString();
      Serial.println(payload);

      StaticJsonDocument<512> doc;
      DeserializationError error = deserializeJson(doc, payload);
      if (!error) {
        float price = doc["bitcoin"]["usd"];
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("BTC/USD:");
        lcd.setCursor(0, 1);
        lcd.print("$");
        lcd.print(price, 2);
      } else {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("JSON error");
        Serial.println("JSON parse failed");
      }
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("HTTP error");
      Serial.printf("HTTP error code: %d\n", httpCode);
    }

    http.end();
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi lost!");
  }

  delay(300000);  // 5 minutes = 300000 ms
}
