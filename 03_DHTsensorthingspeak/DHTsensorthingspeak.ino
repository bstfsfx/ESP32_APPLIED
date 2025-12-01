/*
  Used with permission from the WriteSingleField Example found in the
  ThingSpeak Library (Mathworks).
  
  Any individual who is successful in obtaining a copy of this software and
  the documentation files that go along with it is hereby given permission to
  do so at no cost.
  
  Both the aforementioned notice regarding copyright and this particular
  notice regarding permission are required to be included in any and all
  copies or substantial parts of the software.
*/

#include <ESP8266WiFi.h>
#include "ThingSpeak.h"
#include <DHT.h>  // Include the DHT sensor library

// WiFi credentials
const char* ssid = "MRT85";      // Your network SSID (name)
const char* password = "jackychau";  // Your network password

// ThingSpeak settings
WiFiClient client;
unsigned long myChannelNumber = 1;                // Replace X with your ThingSpeak channel number
const char* myWriteAPIKey = "4GQ0YR9Q6SQ710WK";   // Replace with your ThingSpeak Write API Key

// Timer variables
unsigned long lastTime = 0;
unsigned long timerDelay = 30000;  // 30 seconds delay between updates

// Variables to hold sensor readings
float temperatureC;
float humidity;

// Uncomment if you want to get temperature in Fahrenheit
// float temperatureF;

// DHT22 sensor configuration
#define DHTPIN 2      // GPIO2 (D4 pin on the ESP8266) - Change to your pin
#define DHTTYPE DHT22 // Define the type of DHT sensor

DHT dht(DHTPIN, DHTTYPE);  // Initialize the DHT22 sensor

void setup() {
  Serial.begin(115200);  // Initialize serial communication
  
  // Initialize DHT sensor
  dht.begin(); 
  
  // Set WiFi mode to station and start ThingSpeak
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);  // Initialize ThingSpeak
}

void loop() {
  // Check if 30 seconds have passed
  if ((millis() - lastTime) > timerDelay) {
    
    // Connect or reconnect to WiFi
    if (WiFi.status() != WL_CONNECTED) {
      Serial.print("Attempting to connect to WiFi...");
      while (WiFi.status() != WL_CONNECTED) {
        WiFi.begin(ssid, password);
        delay(5000);
      }
      Serial.println("\nConnected to WiFi.");
    }

    // Get new sensor readings
    temperatureC = dht.readTemperature();   // Reading temperature as Celsius
    humidity = dht.readHumidity();          // Reading humidity

    // Check if any reads failed and exit early (to try again next time)
    if (isnan(temperatureC) || isnan(humidity)) {
      Serial.println("Failed to read from DHT sensor!");
      return;
    }

    Serial.print("Temperature (ºC): ");
    Serial.println(temperatureC);
    
    Serial.print("Humidity (%): ");
    Serial.println(humidity);

    // Uncomment if you want to get temperature in Fahrenheit
    // temperatureF = dht.readTemperature(true);
    // Serial.print("Temperature (ºF): ");
    // Serial.println(temperatureF);

    // Set the fields with the sensor values
    ThingSpeak.setField(1, temperatureC);
    // ThingSpeak.setField(1, temperatureF);  // Use if sending Fahrenheit
    ThingSpeak.setField(2, humidity);

    // Write data to ThingSpeak
    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

    if (x == 200) {
      Serial.println("Channel update successful.");
    } else {
      Serial.println("Problem updating channel. HTTP error code: " + String(x));
    }

    // Update the timer
    lastTime = millis();
  }
}
