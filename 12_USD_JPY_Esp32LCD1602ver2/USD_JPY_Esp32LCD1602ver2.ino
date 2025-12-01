#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>  // Make sure Wire is included

// === Replace with your Wi-Fi credentials ===
const char* ssid = "MRT85";
const char* password = "jackychau";

// === Replace with your CurrencyAPI key ===
const char* apiKey = "cur_live_SLvAzkqHdMN9voUCCVC5iXx0opglC8i0kyeJksXi";
const char* apiURL = "https://api.currencyapi.com/v3/latest?apikey=cur_live_SLvAzkqHdMN9voUCCVC5iXx0opglC8i0kyeJksXi&base_currency=TWD";

// === LCD setup ===
LiquidCrystal_I2C lcd(0x27, 16, 2);  // LCD1602 I2C

// === Button setup ===
const int buttonPin = 1;  // GPIO 1
bool buttonPressed = false;

void setup() {
  Serial.begin(115200);

  // === I2C init with GPIO 21 (SDA) and 22 (SCL) ===
  Wire.begin(21, 22);

  // === LCD init ===
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  // === Button init ===
  pinMode(buttonPin, INPUT_PULLUP);  // Active LOW

  // === Wi-Fi Connect ===
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1000);
  lcd.clear();
}

void loop() {
  // Auto-reconnect Wi-Fi
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(1000);
    return;
  }

  // Button press logic (Active LOW)
  if (digitalRead(buttonPin) == LOW && !buttonPressed) {
    buttonPressed = true;
    fetchExchangeRates();
  }

  // Reset button state
  if (digitalRead(buttonPin) == HIGH) {
    buttonPressed = false;
  }

  delay(100);  // Simple debounce
}

void fetchExchangeRates() {
  HTTPClient http;
  http.begin(apiURL);
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    StaticJsonDocument<2048> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      float usd = doc["data"]["USD"]["value"];
      float jpy = doc["data"]["JPY"]["value"];

      float usdToTwd = 1.0 / usd;
      float jpyToTwd = 1.0 / jpy;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("USD->TWD:");
      lcd.print(usdToTwd, 2);

      lcd.setCursor(0, 1);
      lcd.print("JPY->TWD:");
      lcd.print(jpyToTwd, 2);

      Serial.printf("USD->TWD: %.4f\n", usdToTwd);
      Serial.printf("JPY->TWD: %.4f\n", jpyToTwd);
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("JSON error");
    }
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("HTTP error:");
    lcd.setCursor(0, 1);
    lcd.print(httpCode);
  }

  http.end();
}
