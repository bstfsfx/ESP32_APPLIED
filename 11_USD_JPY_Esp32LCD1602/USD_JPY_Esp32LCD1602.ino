#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>

// === Wi-Fi credentials ===
const char* ssid = "MRT85";
const char* password = "jackychau";

// === API endpoint ===
const char* apiURL = "https://open.er-api.com/v6/latest/TWD";

// === LCD setup ===
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Adjust I2C address if needed

// === Timer setup ===
unsigned long lastFetchTime = 0;
const unsigned long fetchInterval = 2 * 60 * 1000; // 2 minutes in milliseconds

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  WiFi.begin(ssid, password);

  // Wait until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected");
  delay(1000);
  lcd.clear();
}

void loop() {
  // Auto-reconnect WiFi
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(1000);
    return;
  }

  // Fetch every 2 minutes
  if (millis() - lastFetchTime > fetchInterval) {
    fetchExchangeRates();
    lastFetchTime = millis();
  }

  delay(1000);  // Light loop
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
      float usd = doc["rates"]["USD"];
      float jpy = doc["rates"]["JPY"];

      float usdToTwd = 1.0 / usd;
      float jpyToTwd = 1.0 / jpy;

      // Display results
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("USD->TWD:");
      lcd.print(usdToTwd, 2);  // 2 decimal places

      lcd.setCursor(0, 1);
      lcd.print("JPY->TWD:");
      lcd.print(jpyToTwd, 2);

      Serial.printf("USD->TWD: %.4f\n", usdToTwd);
      Serial.printf("JPY->TWD: %.4f\n", jpyToTwd);
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("JSON parse fail");
    }
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("HTTP error");
    lcd.setCursor(0, 1);
    lcd.print(httpCode);
  }

  http.end();
}
