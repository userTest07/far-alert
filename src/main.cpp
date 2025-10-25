
#include <Arduino.h>
#include "DHT.h"

// ----------------------------
// Pin definitions
// ----------------------------
#define DHTPIN 4       // DHT11 data pin connected to GPIO4
#define DHTTYPE DHT11  // DHT 11 type

#define PIRPIN 15      // PIR sensor output connected to GPIO15
#define BUZZERPIN 13   // Buzzer connected to GPIO13
#define LEDPIN 2       // Optional LED connected to GPIO2

// ----------------------------
// Create DHT object
// ----------------------------
DHT dht(DHTPIN, DHTTYPE);


void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(100); // Small delay for serial initialization
  dht.begin();

  pinMode(PIRPIN, INPUT);
  pinMode(BUZZERPIN, OUTPUT);
  pinMode(LEDPIN, OUTPUT);

  digitalWrite(BUZZERPIN, LOW);
  digitalWrite(LEDPIN, LOW);

  Serial.println("🔥 Fire Alert System Initialized 🔥");
}

void loop() {
  // Read temperature and humidity from DHT11
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();  // °C

  // Read PIR sensor
  int motionDetected = digitalRead(PIRPIN);

  // Check for failed reads
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("❌ Error: Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  // Print values to Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Motion: ");
  Serial.println(motionDetected == HIGH ? "Detected" : "None");

  // ----------------------------
  // Fire Alert Condition
  // ----------------------------
  if (temperature > 50.0 || motionDetected == HIGH) {
    Serial.println("🚨 ALERT: Fire or motion detected!");
    digitalWrite(BUZZERPIN, HIGH);
    digitalWrite(LEDPIN, HIGH);
  } else {
    digitalWrite(BUZZERPIN, LOW);
    digitalWrite(LEDPIN, LOW);
  }

  delay(2000); // Adjust reading interval as needed
}
