#ifndef STATUSBAR_H
#define STATUSBAR_H

#include <Adafruit_GFX.h>
#include <GxEPD2_3C.h>
#include <WiFi.h>

class StatusBar {
private:
    GxEPD2_3C<GxEPD2_750c_Z08, 16> *display;
    
    // Battery monitoring (disabled)
    int batteryPin;
    float batteryVoltage;
    int batteryPercentage;
    
    // Status flags
    bool wifiConnected;
    bool sleepMode;
    
    // Display constants - Updated for proper text positioning
    static const int STATUS_BAR_HEIGHT = 40;      // ✅ Increased from 30 to 40
    static const int SMALL_FONT_SIZE = 1;
    static const int ICON_SIZE = 16;
    static const int STATUS_Y = 20;               // ✅ Increased from 5 to 20
    
    // Private helper methods
    void readBatteryVoltage();
    void drawBatteryIcon(int x, int y, int percentage);
    void drawWiFiIcon(int x, int y, bool connected);
    void drawSleepText(int x, int y);
    int getTextWidth(String text, int fontSize);

public:
    // Constructor
    StatusBar(GxEPD2_3C<GxEPD2_750c_Z08, 16> *displayPtr, int batPin = -1);
    
    // Initialization
    void begin();
    
    // Update status information
    void updateBatteryStatus();
    void updateWiFiStatus();
    void setSleepMode(bool sleeping);
    
    // Display methods
    void drawStatusBar();
    void clearStatusBar();
    void drawStatusBarIntegrated();  // ✅ Add this method declaration

    
    // Getters
    float getBatteryVoltage() const { return batteryVoltage; }
    int getBatteryPercentage() const { return batteryPercentage; }
    bool isWiFiConnected() const { return wifiConnected; }
    bool isSleepMode() const { return sleepMode; }
};

#endif
