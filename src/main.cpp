#include <Arduino.h>
#include "DisplayManager.h"
#include "QRCodeManager.h"
#include "WifiPortal.h"
#include "Weather.h"
#include "WeatherDisplay.h"
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include "Location.h"
#include "DHT22.h"
#include "StatusBar.h"  
#include <WiFi.h>
#include "time.h"
#include "SleepWallpaper.h"
#include "custom_eink_image.h"

#define IR_PIN 32  
#define DHT_PIN 4
// #define BATTERY_PIN 35  // ADC pin for battery voltage monitoring - COMMENTED OUT

DHT22Sensor dhtSensor(DHT_PIN);

// Add StatusBar object - Fixed to use correct display type from DisplayManager.h
StatusBar statusBar(&display); // Without battery pin

// Timing constants
const unsigned long DISPLAY_TIMEOUT = 30000;  // 30 seconds awake after IR trigger
const unsigned long WEATHER_UPDATE_INTERVAL = 900000;  // 15 minutes between updates
const unsigned long WIFI_RECONNECT_INTERVAL = 30000;   // 30 seconds between WiFi reconnect intervals
const unsigned long MOTION_DEBOUNCE_TIME = 3000;       // 3 seconds debounce for motion
const unsigned long IR_SETTLE_TIME = 60000;            // 60 seconds IR sensor settling time
unsigned long lastWeatherUpdate = 0;
unsigned long lastWiFiCheck = 0;
unsigned long wakeTime = 0;
unsigned long lastMotionTime = 0;
unsigned long bootTime = 0;

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;   // GMT+5:30 for India
const int daylightOffset_sec = 0;

String weatherCondition;
float weatherTemp;
LocationData deviceLocation;
bool initialSetupComplete = false;
bool wifiCredentialsExist = false;
bool irSensorStable = false;

// IR sensor state tracking
bool previousIRState = false;
bool currentIRState = false;

String getTimeString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "N/A";
  
  char buffer[10];
  strftime(buffer, sizeof(buffer), "%H:%M", &timeinfo);
  return String(buffer);
}

String getDateString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "N/A";
  
  char buffer[15];
  strftime(buffer, sizeof(buffer), "%d-%m-%Y", &timeinfo);
  return String(buffer);
}

String getDayString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "N/A";
  
  char buffer[10];
  strftime(buffer, sizeof(buffer), "%A", &timeinfo);
  return String(buffer);
}

bool isMotionDetected() {
  // Allow IR sensor to settle after boot
  if (!irSensorStable && (millis() - bootTime) < IR_SETTLE_TIME) {
    return false;
  }
  
  if (!irSensorStable) {
    Serial.println("🎯 IR sensor settling period complete - motion detection enabled");
    irSensorStable = true;
    // Initialize the previous state after settling
    previousIRState = digitalRead(IR_PIN);
    Serial.printf("📍 Initial IR state after settling: %s\n", previousIRState ? "HIGH" : "LOW");
  }
  
  // Read current state
  currentIRState = digitalRead(IR_PIN);
  
  // Detect RISING EDGE (LOW to HIGH transition) - this indicates NEW motion
  if (!previousIRState && currentIRState) {
    // Motion detected (transition from LOW to HIGH)
    if ((millis() - lastMotionTime) > MOTION_DEBOUNCE_TIME) {
      lastMotionTime = millis();
      previousIRState = currentIRState; // Update previous state
      Serial.println("🎯 MOTION DETECTED: LOW → HIGH transition!");
      return true;
    } else {
      Serial.println("🔄 Motion debounced - too soon since last detection");
    }
  }
  
  // Update previous state for next check
  previousIRState = currentIRState;
  
  return false;
}

void attemptWiFiReconnection() {
  if (!wifiCredentialsExist) return;
  
  Serial.println("🔄 Attempting WiFi reconnection...");
  WiFi.disconnect();
  delay(1000);
  WiFi.begin(); // Use saved credentials
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.print("✅ WiFi reconnected! IP: ");
    Serial.println(WiFi.localIP());
    lastWiFiCheck = millis();
  } else {
    Serial.println();
    Serial.println("❌ WiFi reconnection failed");
  }
}

// ✅ UPDATED: Simplified function with integrated status bar
void updateWeatherAndDisplayWithStatus() {
  Serial.println("🔄 Updating weather and display...");
  
  // Add delay to ensure stable WiFi connection
  delay(2000);
  
  // Refresh location periodically with retry logic
  bool locationSuccess = false;
  for (int i = 0; i < 2; i++) {
    if (getLocationFromIP(deviceLocation)) {
      Serial.println("✅ Location updated");
      locationSuccess = true;
      break;
    } else {
      Serial.printf("⚠️ Location attempt %d failed, retrying...\n", i + 1);
      delay(1000);
    }
  }

  if (!locationSuccess) {
    Serial.println("⚠️ Using cached location data");
  }
  
  if (fetchWeather(weatherCondition, weatherTemp)) {
    String timeStr = getTimeString();
    String dateStr = getDateString();
    String dayStr = getDayString();
    String locationStr = getLocationString(deviceLocation);
    float indoorTemp = dhtSensor.readTemperature();
    float humidity = dhtSensor.readHumidity();
    
    // Fetch themed content based on time of day
    struct tm timeinfo;
    getLocalTime(&timeinfo);
    int hour = timeinfo.tm_hour;
    
    Content joke, riddle, news;
    
    // Morning (6-12): Tech news and jokes
    if (hour >= 6 && hour < 12) {
        joke = CMSManager::getTechJoke();
        riddle = CMSManager::getTechRiddle();
        news = CMSManager::getTechNews();
    }
    // Afternoon (12-17): Entertainment
    else if (hour >= 12 && hour < 17) {
        int choice = random(2);
        joke = choice ? CMSManager::getBollywoodJoke() : CMSManager::getHollywoodJoke();
        news = choice ? CMSManager::getBollywoodNews() : CMSManager::getHollywoodNews();
        riddle = CMSManager::getRiddle("movies");
    }
    // Evening (17-22): Mix of politics and sports
    else if (hour >= 17 && hour < 22) {
        joke = CMSManager::getSportsJoke();
        riddle = CMSManager::getRiddle("general");
        news = CMSManager::getPoliticsNews();
    }
    // Night (22-6): Science and brain teasers
    else {
        joke = CMSManager::getJoke("general");
        riddle = CMSManager::getScienceRiddle();
        news = CMSManager::getScienceNews();
    }
    
    Serial.println("📺 Updating display with integrated status bar...");
    delay(500);
    
    // ✅ SINGLE FUNCTION CALL - Everything is now integrated
    showWeatherOnDisplay(weatherCondition, weatherTemp, indoorTemp, humidity, timeStr, dateStr, dayStr, locationStr);
    
    // ✅ NO additional display.display() call needed!
    
    lastWeatherUpdate = millis();
    wakeTime = millis(); // Reset sleep timer after display update
    Serial.println("✅ Weather display with integrated status bar updated successfully");
  } else {
    Serial.println("⚠️ Failed to fetch weather data");
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  
  bootTime = millis();
  
  // Configure pins
  pinMode(IR_PIN, INPUT);

  // --- Wake-up reason ---
  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();
  if (wakeup_reason == ESP_SLEEP_WAKEUP_EXT0) {
    Serial.println("✅ Woke up from IR motion sensor");
    initialSetupComplete = true;
    irSensorStable = true; // Skip settling time on wake from motion
    // Initialize IR state tracking after wake from motion
    previousIRState = true; // Assume it was HIGH before going LOW to wake us up
  } else {
    Serial.println("🔄 Power-on reset - IR sensor needs settling time");
    initialSetupComplete = false;
    irSensorStable = false;
  }

  // Initialize hardware
  setupPowerEnable();
  delay(100); // Allow power to stabilize
  initDisplay();
  dhtSensor.begin();
  
  // Initialize StatusBar (without battery monitoring)
  statusBar.begin();
  Serial.println("📊 StatusBar initialized (Battery monitoring disabled)");

  // Show welcome message only on first boot (not on wake from sleep)
  if (!initialSetupComplete) {
    showWelcomeMessage();
    delay(1000);
  }

  // Initialize wake time
  wakeTime = millis();

  // WiFi Connection Logic
  Serial.println("🔍 Checking for saved WiFi credentials...");
  
  // Try to connect with saved credentials
  WiFi.begin();
  delay(100);
  
  int wifiAttempts = 0;
  while (WiFi.status() != WL_CONNECTED && wifiAttempts < 20) {
    delay(500);
    Serial.print(".");
    wifiAttempts++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    // Successfully connected with saved credentials
    Serial.print("✅ Connected to WiFi: ");
    Serial.println(WiFi.SSID());
    Serial.print("📡 IP Address: ");
    Serial.println(WiFi.localIP());
    wifiCredentialsExist = true;
    
    // Enable WiFi auto-reconnect
    WiFi.setAutoReconnect(true);
    WiFi.persistent(true);
    
  } else {
    // No saved credentials or connection failed
    Serial.println("❌ No saved WiFi credentials or connection failed");
    
    if (!initialSetupComplete) {
      // Only show portal on first boot, not on wake from sleep
      Serial.println("🌐 Starting WiFi setup portal...");
      showQRCode("WIFI:T:WPA;S:ESP32-Setup;P:setup1234;;");
      startWifiPortal();
      
      if (WiFi.status() == WL_CONNECTED) {
        wifiCredentialsExist = true;
        WiFi.setAutoReconnect(true);
        WiFi.persistent(true);
        Serial.print("✅ WiFi configured! Connected to: ");
        Serial.println(WiFi.SSID());
      }
    }
  }

  // Configure NTP only if WiFi is connected
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("⏰ Configuring NTP time sync...");
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    
    struct tm timeinfo;
    int ntpTries = 0;
    
    // Extended NTP sync with more retries
    while (!getLocalTime(&timeinfo) && ntpTries < 30) {
      delay(1000); // Increased delay
      Serial.print(".");
      ntpTries++;
    }
    Serial.println();
    
    if (getLocalTime(&timeinfo)) {
      Serial.println("✅ NTP time synchronized!");
    } else {
      Serial.println("⚠️ Failed to synchronize NTP time - continuing with local time");
    }

    // Perform initial weather and location update (with integrated status bar)
    updateWeatherAndDisplayWithStatus();
  } else {
    Serial.println("⚠️ No WiFi connection - skipping online features");
  }

  // Configure wake-up source for deep sleep
  esp_sleep_enable_ext0_wakeup((gpio_num_t)IR_PIN, 0);
  
  // Mark initial setup as complete
  initialSetupComplete = true;
  lastWiFiCheck = millis();
  
  Serial.println("🎯 Setup complete - entering main loop");
  
  // If not woken by motion, start IR settling period
  if (wakeup_reason != ESP_SLEEP_WAKEUP_EXT0) {
    Serial.println("⏳ IR sensor settling for 60 seconds...");
  }
}

void loop() {
  unsigned long currentTime = millis();
  
  // Check for motion detection
  if (isMotionDetected()) {
    Serial.println("✅ Valid motion detected! Resetting sleep timer...");
    statusBar.setSleepMode(false); // Wake up from sleep mode
    wakeTime = currentTime;
  }
  
  // Show IR sensor status every 15 seconds during settling
  static unsigned long lastStatusTime = 0;
  if (!irSensorStable && (currentTime - lastStatusTime) > 15000) {
    unsigned long remaining = IR_SETTLE_TIME - (currentTime - bootTime);
    Serial.println("⏳ IR sensor settling... " + String(remaining/1000) + "s remaining");
    Serial.printf("📊 Current IR state: %s\n", digitalRead(IR_PIN) ? "HIGH" : "LOW");
    lastStatusTime = currentTime;
  }
  
  // Periodic WiFi connection check (only if credentials exist)
  if (wifiCredentialsExist && (currentTime - lastWiFiCheck) >= WIFI_RECONNECT_INTERVAL) {
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("⚠️ WiFi connection lost - attempting reconnection...");
      attemptWiFiReconnection();
    } else {
      Serial.println("📶 WiFi connection healthy");
    }
    lastWiFiCheck = currentTime;
  }
  
  // Periodic weather update (only if WiFi is connected)
  if (WiFi.status() == WL_CONNECTED && 
      (currentTime - lastWeatherUpdate) >= WEATHER_UPDATE_INTERVAL) {
    Serial.println("🔄 Weather update interval reached");
    updateWeatherAndDisplayWithStatus(); // Use integrated function
  }
  
  // ✅ UPDATED: Sleep logic with integrated status bar
  if (wakeTime > 0 && (currentTime - wakeTime) >= DISPLAY_TIMEOUT) {
    Serial.println("💤 No activity for 30 seconds");
    
    // Set sleep mode and show sleeping message with integrated approach
    statusBar.setSleepMode(true);
    
    // Keep the last weather data on display before sleep
    String timeStr = getTimeString();
    String dateStr = getDateString();
    String dayStr = getDayString();
    String locationStr = getLocationString(deviceLocation);
    float indoorTemp = dhtSensor.readTemperature();
    float humidity = dhtSensor.readHumidity();

    // Display sleep image
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        
        // Draw black layer
        display.drawBitmap(0, 0, blackLayer, EINK_W, EINK_H, GxEPD_BLACK);
        
        // Draw red layer
        display.drawBitmap(0, 0, redLayer, EINK_W, EINK_H, GxEPD_RED);

        // Draw status bar on top
        statusBar.setSleepMode(true);
        statusBar.drawStatusBarIntegrated();
        
    } while (display.nextPage());
    
    delay(3000); // Show image for 3 seconds
    
    Serial.println("🎯 Going to deep sleep...");
    Serial.println("📱 Wake source: IR motion sensor LOW (GPIO32)");
    Serial.flush();
    delay(100);
    esp_deep_sleep_start();
  }
  
  delay(100);
}
