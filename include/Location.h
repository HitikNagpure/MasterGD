#pragma once
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

struct LocationData {
  String city;
  String region;
  String country;
  String countryCode;
  float latitude;
  float longitude;
  String timezone;
  String publicIP;
  bool isValid;
};

// Function to get public IP address
bool getPublicIP(String &publicIP);

// Function to get location data from IP
bool getLocationFromIP(LocationData &location);

// Function to get formatted location string for display
String getLocationString(const LocationData &location);
