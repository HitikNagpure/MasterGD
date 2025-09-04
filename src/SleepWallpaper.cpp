#include "SleepWallpaper.h"
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSans12pt7b.h>

void showSleepWallpaper() {
  display.setFullWindow();
  display.firstPage();
  
  do {
    // Clear screen with white background
    display.fillScreen(GxEPD_WHITE);
    
    // For now, show a simple branding wallpaper
    drawBrandingWallpaper();
    
    // You can switch to test pattern by uncommenting below and commenting above
    // drawTestPattern();
    
  } while (display.nextPage());
  
  Serial.println("Sleep wallpaper displayed");
}

void drawTestPattern() {
  // Draw a simple geometric test pattern
  
  // Draw border
  display.drawRect(10, 10, display.width()-20, display.height()-20, GxEPD_BLACK);
  display.drawRect(15, 15, display.width()-30, display.height()-30, GxEPD_RED);
  
  // Draw some circles
  int centerX = display.width() / 2;
  int centerY = display.height() / 2;
  
  display.drawCircle(centerX, centerY, 100, GxEPD_BLACK);
  display.drawCircle(centerX, centerY, 80, GxEPD_RED);
  display.fillCircle(centerX, centerY, 60, GxEPD_BLACK);
  
  // Draw some lines
  display.drawLine(0, 0, display.width(), display.height(), GxEPD_RED);
  display.drawLine(display.width(), 0, 0, display.height(), GxEPD_BLACK);
  
  // Add test text
  display.setFont(&FreeSans12pt7b);
  display.setTextColor(GxEPD_BLACK);
  
  const char* testText = "Sleep Mode Test Pattern";
  int16_t x1, y1;
  uint16_t w1, h1;
  display.getTextBounds(testText, 0, 0, &x1, &y1, &w1, &h1);
  display.setCursor((display.width() - w1) / 2, display.height() - 50);
  display.print(testText);
}

void drawBrandingWallpaper() {
  // Create a simple branded sleep screen
  
  int centerX = display.width() / 2;
  int centerY = display.height() / 2;
  
  // Draw a decorative border
  display.drawRect(20, 20, display.width()-40, display.height()-40, GxEPD_BLACK);
  display.drawRect(25, 25, display.width()-50, display.height()-50, GxEPD_RED);
  
  // Company logo area (simple geometric design)
  // Draw a stylized "T" for Thumbstack
  int logoSize = 80;
  int logoX = centerX - logoSize/2;
  int logoY = centerY - logoSize - 30;
  
  // T shape
  display.fillRect(logoX, logoY, logoSize, 15, GxEPD_BLACK);
  display.fillRect(logoX + logoSize/2 - 7, logoY, 15, logoSize, GxEPD_BLACK);
  
  // Add some decorative elements around the logo
  display.drawCircle(logoX - 30, logoY + 40, 8, GxEPD_RED);
  display.drawCircle(logoX + logoSize + 30, logoY + 40, 8, GxEPD_RED);
  display.fillCircle(logoX - 30, logoY + 40, 4, GxEPD_RED);
  display.fillCircle(logoX + logoSize + 30, logoY + 40, 4, GxEPD_RED);
  
  // Company name
  display.setFont(&FreeSansBold18pt7b);
  display.setTextColor(GxEPD_BLACK);
  
  const char* companyName = "Thumbstack Technologies";
  int16_t x1, y1;
  uint16_t w1, h1;
  display.getTextBounds(companyName, 0, 0, &x1, &y1, &w1, &h1);
  display.setCursor((display.width() - w1) / 2, centerY + 20);
  display.print(companyName);
  
  // Sleep mode indicator
  display.setFont(&FreeSans12pt7b);
  display.setTextColor(GxEPD_RED);
  
  const char* sleepText = "Device in Sleep Mode";
  display.getTextBounds(sleepText, 0, 0, &x1, &y1, &w1, &h1);
  display.setCursor((display.width() - w1) / 2, centerY + 60);
  display.print(sleepText);
  
  // Wake instruction
  display.setTextColor(GxEPD_BLACK);
  const char* wakeText = "Move to wake up";
  display.getTextBounds(wakeText, 0, 0, &x1, &y1, &w1, &h1);
  display.setCursor((display.width() - w1) / 2, centerY + 90);
  display.print(wakeText);
  
  // Add some corner decorations
  // Top corners
  display.fillTriangle(30, 30, 60, 30, 30, 60, GxEPD_RED);
  display.fillTriangle(display.width()-30, 30, display.width()-60, 30, display.width()-30, 60, GxEPD_RED);
  
  // Bottom corners
  display.fillTriangle(30, display.height()-30, 60, display.height()-30, 30, display.height()-60, GxEPD_RED);
  display.fillTriangle(display.width()-30, display.height()-30, display.width()-60, display.height()-30, display.width()-30, display.height()-60, GxEPD_RED);
}