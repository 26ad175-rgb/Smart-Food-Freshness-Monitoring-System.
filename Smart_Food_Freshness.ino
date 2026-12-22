/*
 Smart Food Freshness Monitoring System - starter Arduino sketch
 Example setup: Arduino Uno, DHT11 DATA -> D2, MQ analogue output -> A0,
 buzzer -> D8, status LED -> D13.
 Confirm actual hardware, pinout and voltage limits before connecting.
 This educational prototype does NOT certify food safety.
*/
#include <DHT.h>

#define DHT_PIN 2
#define DHT_TYPE DHT11

const int GAS_SENSOR_PIN = A0;
const int BUZZER_PIN = 8;
const int STATUS_LED_PIN = 13;

// Example only: calibrate using your actual sensor and test conditions.
const int GAS_WARNING_THRESHOLD = 450;

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(GAS_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(STATUS_LED_PIN, LOW);
  Serial.println("Smart Food Freshness Monitoring System");
  Serial.println("Sensor status is an indication only, not proof of food safety.");
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  int gasValue = analogRead(GAS_SENSOR_PIN);

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("SENSOR ERROR: Check DHT wiring and sensor.");
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(STATUS_LED_PIN, LOW);
    delay(2000);
    return;
  }

  Serial.print("Temperature: "); Serial.print(temperature);
  Serial.print(" C | Humidity: "); Serial.print(humidity);
  Serial.print(" % | Gas sensor raw value: "); Serial.println(gasValue);

  // Illustrative rule only; replace with calibrated, food-specific limits.
  if (gasValue >= GAS_WARNING_THRESHOLD) {
    Serial.println("STATUS: WARNING - inspect the sample and storage conditions.");
    digitalWrite(STATUS_LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000, 250);
  } else {
    Serial.println("STATUS: NORMAL - within the example gas threshold.");
    digitalWrite(STATUS_LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }

  Serial.println("----------------------------------------");
  delay(2000);
}
