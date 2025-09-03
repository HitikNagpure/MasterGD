#include "Location.h"

bool getPublicIP(String &publicIP) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ WiFi not connected!");
    return false;
  }

  HTTPClient http;
  http.begin("http://httpbin.org/ip");  // Simple service to get public IP
  http.setTimeout(5000);  // 5 second timeout
  
  int httpCode = http.GET();
  
  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    JsonDocument doc;  // Changed from DynamicJsonDocument
    
    if (deserializeJson(doc, payload) == DeserializationError::Ok) {
      publicIP = doc["origin"].as<String>();
      http.end();
      Serial.println("✅ Public IP: " + publicIP);
      return true;
    }
  } else {
    Serial.printf("❌ Failed to get public IP, HTTP code: %d\n", httpCode);
  }
  
  http.end();
  return false;
}

bool getLocationFromIP(LocationData &location) {
  // First get public IP
  if (!getPublicIP(location.publicIP)) {
    location.isValid = false;
    return false;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ WiFi not connected!");
    location.isValid = false;
    return false;
  }

  HTTPClient http;
  // Using ip-api.com - free service (no API key needed)
  String url = "http://ip-api.com/json/" + location.publicIP + "?fields=status,message,country,countryCode,region,city,lat,lon,timezone,query";
  
  http.begin(url);
  http.setTimeout(10000);  // 10 second timeout for location lookup
  
  int httpCode = http.GET();
  
  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    JsonDocument doc;  // Changed from DynamicJsonDocument
    
    if (deserializeJson(doc, payload) == DeserializationError::Ok) {
      String status = doc["status"].as<String>();
      
      if (status == "success") {
        location.city = doc["city"].as<String>();
        location.region = doc["region"].as<String>();
        location.country = doc["country"].as<String>();
        location.countryCode = doc["countryCode"].as<String>();
        location.latitude = doc["lat"].as<float>();
        location.longitude = doc["lon"].as<float>();
        location.timezone = doc["timezone"].as<String>();
        location.isValid = true;
        
        Serial.println("✅ Location detected:");
        Serial.println("   City: " + location.city);
        Serial.println("   Region: " + location.region);
        Serial.println("   Country: " + location.country);
        Serial.println("   Coordinates: " + String(location.latitude, 4) + ", " + String(location.longitude, 4));
        
        http.end();
        return true;
      } else {
        Serial.println("❌ Location API error: " + doc["message"].as<String>());
      }
    } else {
      Serial.println("❌ Failed to parse location JSON");
    }
  } else {
    Serial.printf("❌ Location HTTP request failed, code: %d\n", httpCode);
  }
  
  http.end();
  location.isValid = false;
  return false;
}

String getLocationString(const LocationData &location) {
  if (!location.isValid) {
    return "Location: Unknown";
  }
  
  // Format: "City, Region, Country"
  String locationStr = location.city;
  
  if (location.region.length() > 0 && location.region != location.city) {
    locationStr += ", " + location.region;
  }
  
  if (location.country.length() > 0) {
    locationStr += ", " + location.country;
  }
  
  return locationStr;
}
