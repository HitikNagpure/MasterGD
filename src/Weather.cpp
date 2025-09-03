#include "Weather.h"

bool fetchWeather(String &condition, float &temperature) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ WiFi not connected!");
    return false;
  }

  HTTPClient http;
  String url = "http://api.openweathermap.org/data/2.5/weather?q=";
  url += CITY_NAME;
  url += "&appid=";
  url += OPENWEATHER_API_KEY;
  url += "&units=";
  url += UNITS;

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    JsonDocument doc;  // Changed from DynamicJsonDocument
    deserializeJson(doc, payload);

    condition   = doc["weather"][0]["main"].as<String>();
    temperature = doc["main"]["temp"].as<float>();

    http.end();
    return true;
  } else {
    Serial.printf("❌ HTTP request failed, code: %d\n", httpCode);
  }

  http.end();
  return false;
}
