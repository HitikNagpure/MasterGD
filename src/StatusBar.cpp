#include "StatusBar.h"
#include <Fonts/FreeMonoBold12pt7b.h>

StatusBar::StatusBar(GxEPD2_3C<GxEPD2_750c_Z08, 16> *displayPtr, int batPin) 
    : display(nullptr), batteryPin(batPin), batteryVoltage(0.0), batteryPercentage(0),
      wifiConnected(false), sleepMode(false) {
    if (!displayPtr) return;
    display = displayPtr;
}

void StatusBar::begin() {
    if (batteryPin >= 0) {
        pinMode(batteryPin, INPUT);
        analogReadResolution(12);
        updateBatteryStatus();
    }
    
    updateWiFiStatus();
}

void StatusBar::readBatteryVoltage() {
    batteryVoltage = 3.7;
    batteryPercentage = 75;
}

void StatusBar::updateBatteryStatus() {
    if (batteryPin >= 0) {
        readBatteryVoltage();
    }
}

void StatusBar::updateWiFiStatus() {
    wifiConnected = (WiFi.status() == WL_CONNECTED);
}

void StatusBar::setSleepMode(bool sleeping) {
    sleepMode = sleeping;
}

int StatusBar::getTextWidth(String text, int fontSize) {
    // More accurate text width calculation for 12pt font
    return text.length() * 14; // 14 pixels per character for 12pt font
}

void StatusBar::drawBatteryIcon(int x, int y, int percentage) {
    return; // Battery disabled
}

void StatusBar::drawWiFiIcon(int x, int y, bool connected) {
    if (!connected) return;
    
    display->setTextColor(GxEPD_RED);
    display->setFont(&FreeMonoBold12pt7b);
    display->setTextSize(1);
    
    display->setCursor(x, y + 20);
    display->print("WiFi");
}

void StatusBar::drawSleepText(int x, int y) {
    if (!sleepMode) return;
    
    display->setTextColor(GxEPD_RED);
    display->setFont(&FreeMonoBold12pt7b);
    display->setTextSize(1);
    
    display->setCursor(x, y + 20);
    display->print("Sleeping...");
}

void StatusBar::clearStatusBar() {
    // Clear the top status area - make it bigger to ensure no cutoff
    display->fillRect(0, 0, display->width(), 30, GxEPD_WHITE);
}

void StatusBar::drawStatusBar() {
    updateWiFiStatus();
    
    // Clear the status bar area first
    clearStatusBar();
    
    int displayWidth = display->width();
    int currentX = displayWidth - 15; // More margin from right edge
    int statusY = 5;  // Start position from top
    
    Serial.printf("🔧 Display width: %d, Starting X: %d\n", displayWidth, currentX);
    
    // 1. Draw "Sleeping..." text (rightmost)
    if (sleepMode) {
        String sleepText = "Sleeping...";
        int sleepTextWidth = getTextWidth(sleepText, 1);
        currentX -= sleepTextWidth;
        
        Serial.printf("🔧 Drawing sleep text at X=%d (width=%d)\n", currentX, sleepTextWidth);
        drawSleepText(currentX, statusY);
        currentX -= 30; // More spacing between elements
    }
    
    // 2. Draw WiFi text (to the left of sleeping text)
    if (wifiConnected && !sleepMode) {
        String wifiText = "WiFi";
        int wifiWidth = getTextWidth(wifiText, 1);
        currentX -= wifiWidth;
        
        Serial.printf("🔧 Drawing WiFi text at X=%d (width=%d)\n", currentX, wifiWidth);
        drawWiFiIcon(currentX, statusY, wifiConnected);
        currentX -= 30; // More spacing
    }
    
    Serial.println("📊 Status bar drawing completed");
}

// ✅ NEW METHOD: Integrated drawing for use within firstPage()/nextPage() loops
void StatusBar::drawStatusBarIntegrated() {
    if (!display) return;
    
    updateWiFiStatus();
    
    int displayWidth = display->width();
    int currentX = displayWidth - 20; // Safe margin from right edge
    int statusY = 0;  // Top edge
    const int STATUS_BAR_HEIGHT = 25;  // Reduced height for minimal impact
    
    // Only clear the top right corner where status indicators will be
    display->fillRect(displayWidth/2, 0, displayWidth/2, STATUS_BAR_HEIGHT, GxEPD_WHITE);
    
    // Set font and color with error checking
    if (!display->epd2.hasColor) {
        display->setTextColor(GxEPD_BLACK);  // Fallback to black if no color support
    } else {
        display->setTextColor(GxEPD_RED);
    }
    display->setFont(&FreeMonoBold12pt7b);
    display->setTextSize(1);
    
    // 1. Draw "Sleeping..." text (rightmost)
    if (sleepMode) {
        String sleepText = "Sleeping...";
        int sleepTextWidth = getTextWidth(sleepText, 1);
        currentX -= sleepTextWidth;
        display->setCursor(currentX, statusY + 25);
        display->print(sleepText);
        currentX -= 40; // Spacing
    }
    
    // 2. Draw WiFi text (to the left of sleeping text)
    if (wifiConnected && !sleepMode) {
        String wifiText = "WiFi";
        int wifiWidth = getTextWidth(wifiText, 1);
        currentX -= wifiWidth;
        display->setCursor(currentX, statusY + 25);
        display->print(wifiText);
    }
}
