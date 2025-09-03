// #ifndef DHT22_SENSOR_H
// #define DHT22_SENSOR_H

// #include <Arduino.h>
// #include "DHT.h"

// class DHT22Sensor {
//   public:
//     DHT22Sensor(uint8_t pin);          // Constructor
//     void begin();                       // Initialize sensor
//     float readTemperature();            // Read temperature in Celsius
//     float readHumidity();               // Read humidity %
//   private:
//     DHT dht;
// };

// #endif

#pragma once
#include <DHT.h>

class DHT22Sensor {
private:
  DHT dht;
  int pin;
  
public:
  DHT22Sensor(int pin);
  void begin();
  float readTemperature();
  float readHumidity();
  bool isValid();
};
