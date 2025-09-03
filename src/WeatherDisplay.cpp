#include "WeatherDisplay.h"
#include "DisplayManager.h"
#include "StatusBar.h"  // ✅ Add this include
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans9pt7b.h>

// ✅ External reference to status bar
extern StatusBar statusBar;

void showWeatherOnDisplay(const String& condition, float outdoorTemp,
                          float indoorTemp, float humidity,
                          const String& timeStr, const String& dateStr, 
                          const String& dayStr, const String& locationStr) {
  
  display.setFullWindow();
  display.firstPage();
  
  do {
    // ✅ STEP 1: Clear screen
    display.fillScreen(GxEPD_WHITE);

    // ✅ STEP 2: Draw status bar FIRST (integrated into the same loop)
    statusBar.drawStatusBarIntegrated();

    // ✅ STEP 3: Location at top left (RED text) - Safe Y position
    display.setFont(&FreeSans9pt7b);
    display.setTextColor(GxEPD_RED);
    display.setCursor(10, 50);  // ✅ More space from status bar
    display.println(locationStr);

    // ✅ STEP 4: Weather info in BLACK
    display.setFont(&FreeSansBold12pt7b);
    display.setTextColor(GxEPD_BLACK);

    // Weather Condition
    display.setCursor(10, 80);
    display.print("Weather: ");
    display.println(condition);

    // Outdoor Temp
    display.setCursor(10, 110);
    display.print("Outdoor: ");
    display.print(outdoorTemp, 1);
    display.println("C");

    // Indoor Temp
    display.setCursor(10, 140);
    display.print("Indoor: ");
    display.print(indoorTemp, 1);
    display.println("C");

    // Humidity
    display.setCursor(10, 170);
    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println("%");

    // Time
    display.setCursor(10, 200);
    display.print("Time: ");
    display.println(timeStr);

    // Date
    display.setCursor(10, 230);
    display.print("Date: ");
    display.println(dateStr);

    // Day
    display.setCursor(10, 260);
    display.print("Day: ");
    display.println(dayStr);

  } while (display.nextPage());
  
  Serial.println("📺 Weather display with integrated status bar completed");
}
