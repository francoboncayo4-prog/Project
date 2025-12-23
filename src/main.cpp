#include <WiFi.h>
#include <Wire.h>
#include <BH1750.h>
#include <DHT.h>
#include <Adafruit_Sensor.h>
#include <Firebase_ESP_Client.h>  // Required for Firebase v4
#include <Firebase_ESP32.h>       // Optional, for older examples

// Replace with your Wi-Fi credentials
#define WIFI_SSID "Akira"
#define WIFI_PASSWORD "123456789"

// Replace with your Firebase project credentials
#define API_KEY "A7Qq4PzMUSG3h6kQIyDU2wGj3KazRsLlcBvGPU2c"
#define DATABASE_URL "https://virtual-esp32-monitor-2dbca-default-rtdb.asia-southeast1.firebasedatabase.app/

// DHT setup
#define DHTPIN 4         // GPIO pin where DHT is connected
#define DHTTYPE DHT22    // DHT11 or DHT22
DHT dht(DHTPIN, DHTTYPE);

// BH1750 setup
BH1750 lightMeter;

// Firebase objects
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);

  // Connect Wi-Fi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");

  // Initialize sensors
  dht.begin();
  Wire.begin();
  lightMeter.begin();

  // Initialize Firebase
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  Firebase.begin(&config, &auth);

  Serial.println("Setup complete");
}

void loop() {
  // Read DHT sensor
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Read BH1750 sensor
  float lux = lightMeter.readLightLevel();

  // Print to Serial
  Serial.print("Temperature: "); Serial.println(temperature);
  Serial.print("Humidity: "); Serial.println(humidity);
  Serial.print("Light: "); Serial.println(lux);

  // Upload to Firebase
  if (Firebase.RTDB.setFloat(&fbdo, "/temperature", temperature)) {
    Serial.println("Temperature sent to Firebase");
  } else {
    Serial.println(fbdo.errorReason());
  }

  if (Firebase.RTDB.setFloat(&fbdo, "/humidity", humidity)) {
    Serial.println("Humidity sent to Firebase");
  } else {
    Serial.println(fbdo.errorReason());
  }

  if (Firebase.RTDB.setFloat(&fbdo, "/light", lux)) {
    Serial.println("Light sent to Firebase");
  } else {
    Serial.println(fbdo.errorReason());
  }

  delay(5000); // Wait 5 seconds before next loop
}