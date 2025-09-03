// #include "DHT22.h"


// // Constructor
// DHT22Sensor::DHT22Sensor(uint8_t pin) : dht(pin, DHT22) {}

// // Initialize sensor
// void DHT22Sensor::begin() {
//   dht.begin();
// }

// // Read temperature in Celsius
// float DHT22Sensor::readTemperature() {
//   return dht.readTemperature();
// }

// // Read humidity %
// float DHT22Sensor::readHumidity() {
//   return dht.readHumidity();
// }

#include "DHT22.h"

DHT22Sensor::DHT22Sensor(int pin) : pin(pin), dht(pin, DHT22) {}

void DHT22Sensor::begin() {
  dht.begin();
}

float DHT22Sensor::readTemperature() {
  float temp = dht.readTemperature();
  return isnan(temp) ? 0.0 : temp;
}

float DHT22Sensor::readHumidity() {
  float hum = dht.readHumidity();
  return isnan(hum) ? 0.0 : hum;
}

bool DHT22Sensor::isValid() {
  return !isnan(dht.readTemperature()) && !isnan(dht.readHumidity());
}

