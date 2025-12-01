#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>

const char* ssid = "MRT85";
const char* password = "jackychau";

LiquidCrystal_I2C lcd(0x27, 16, 2);  // 16x2 LCD

const char* btcURL = "https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd";
const char* fxURL = "https://open.er-api.com/v6/latest/USD";

const unsigned long updateInterval = 2 * 60 * 1000;  // 2 minutes
unsigned long lastUpdate = 0;
unsigned long lastDisplaySwitch = 0;

float btcPrice = 0.0;
float usdToTwd = 0.0;
String localTime = "N/A";

// Set your local time zone offset (e.g., Taiwan is +8 hours)
const int timeZoneOffset = 8;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  WiFi.begin(ssid, password);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 20) {
    delay(500);
    lcd.print(".");
    retries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected");
    delay(1000);
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Failed");
    delay(2000);
  }
}

float getBTCPrice() {
  HTTPClient http;
  http.begin(btcURL);
  int httpCode = http.GET();

  float price = 0.0;
  if (httpCode == 200) {
    String payload = http.getString();
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload);
    if (!error) {
      price = doc["bitcoin"]["usd"];
    }
  }

  http.end();
  return price;
}

float getTWDExchange(float& rate, String& localTimeOut) {
  HTTPClient http;
  http.begin(fxURL);
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    StaticJsonDocument<4096> doc;
    DeserializationError error = deserializeJson(doc, payload);
    if (!error) {
      rate = doc["rates"]["TWD"];
      String utcTime = doc["time_last_update_utc"].as<String>();  // Format: "2025-05-27 14:36:00+0000"

      // Extract time elements
      int year = utcTime.substring(2, 4).toInt(); // e.g. "25" from "2025"
      int month = utcTime.substring(5, 7).toInt();
      int day = utcTime.substring(8, 10).toInt();
      int hour = utcTime.substring(11, 13).toInt();
      int minute = utcTime.substring(14, 16).toInt();

      // Apply time zone offset
      hour += timeZoneOffset;
      if (hour >= 24) {
        hour -= 24;
        day++;  // simple day rollover, no month-end handling for now
      }

      char buffer[17];
      int shortYear = year % 100;  // convert 2025 → 25
      snprintf(buffer, sizeof(buffer), "%02d-%02d-%02d %02d:%02d", day, month, shortYear, hour, minute);
      localTimeOut = String(buffer);
    }
  }

  http.end();
  return rate;
}

void displayRates() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("BTC:");
  lcd.print(btcPrice, 0);
  lcd.print(" USD");

  lcd.setCursor(0, 1);
  lcd.print("USD->TWD:");
  lcd.print(usdToTwd, 2);
}

void displayUpdateTime() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Last Update:");
  lcd.setCursor(0, 1);
  lcd.print(localTime);  // already trimmed and formatted
}

void fetchData() {
  connectWiFi();
  if (WiFi.status() == WL_CONNECTED) {
    btcPrice = getBTCPrice();
    getTWDExchange(usdToTwd, localTime);
  }
}

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();

  connectWiFi();
  fetchData();
  lastUpdate = millis();
  lastDisplaySwitch = millis();
}

void loop() {
  // Reconnect WiFi if disconnected
  connectWiFi();

  // Fetch new data every 2 minutes
  if (millis() - lastUpdate >= updateInterval) {
    fetchData();
    lastUpdate = millis();
  }

  // 10-second cycle for display switching
  unsigned long now = millis();
  unsigned long cycleTime = (now - lastDisplaySwitch) % 10000;

  if (cycleTime < 7000) {
    displayRates();  // 7 seconds
  } else {
    displayUpdateTime();  // 3 seconds
  }

  delay(1000);  // Refresh every second
}
