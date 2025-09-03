void StatusBar::drawStatusBarIntegrated() {
    updateWiFiStatus();
    
    int displayWidth = display->width();
    int currentX = displayWidth - 20; // Safe margin from right edge
    int statusY = 0;  // Top edge
    
    Serial.printf("🔧 Integrated status bar - Display width: %d\n", displayWidth);
    
    // Clear status area first
    display->fillRect(0, 0, displayWidth, 35, GxEPD_WHITE);
    
    // Set font and color
    display->setTextColor(GxEPD_RED);
    display->setFont(&FreeMonoBold12pt7b);
    display->setTextSize(1);
    
    // 1. Draw "Sleeping..." text (rightmost)
    if (sleepMode) {
        String sleepText = "Sleeping...";
        int sleepTextWidth = getTextWidth(sleepText, 1);
        currentX -= sleepTextWidth;
        
        // ✅ FIXED: Proper positioning for integrated drawing
        display->setCursor(currentX, statusY + 25);  // 25px from top for proper baseline
        display->print(sleepText);
        
        Serial.printf("💤 Sleep text drawn at X=%d, Y=%d\n", currentX, statusY + 25);
        currentX -= 40; // Spacing
    }
    
    // 2. Draw WiFi text (to the left of sleeping text)
    if (wifiConnected && !sleepMode) {
        String wifiText = "WiFi";
        int wifiWidth = getTextWidth(wifiText, 1);
        currentX -= wifiWidth;
        
        // ✅ FIXED: Proper positioning for integrated drawing
        display->setCursor(currentX, statusY + 25);  // 25px from top for proper baseline
        display->print(wifiText);
        
        Serial.printf("📶 WiFi text drawn at X=%d, Y=%d\n", currentX, statusY + 25);
    }
    
    Serial.println("📊 Integrated status bar drawing completed");
}
