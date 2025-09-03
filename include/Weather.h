#pragma once
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>

// Replace with your OpenWeather API key
#define OPENWEATHER_API_KEY "b17b25fe1a3d45d35c650828fce5ca2d"

// Replace with your city or coordinates
#define CITY_NAME "Mumbai,in"
#define UNITS "metric"  // "metric" for °C, "imperial" for °F

// Function to fetch weather data
bool fetchWeather(String &condition, float &temperature);
