#include "WeatherDisplay.h"
#include "DisplayManager.h"
#include "StatusBar.h"
#include "CMSManager.h"
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans9pt7b.h>

// ✅ External reference to status bar
extern StatusBar statusBar;

// Helper function to draw a border with label
void drawBorderWithLabel(const char* label, int x, int y, int w, int h) {
    // Draw border
    display.drawRect(x, y, w, h, GxEPD_BLACK);
    
    // Draw label background
    int labelWidth = strlen(label) * 12; // Approximate width
    display.fillRect(x + 10, y - 10, labelWidth, 20, GxEPD_WHITE);
    
    // Draw label text
    display.setFont(&FreeSans9pt7b);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(x + 15, y + 5);
    display.print(label);
}

void showWeatherOnDisplay(const String& condition, float outdoorTemp,
                          float indoorTemp, float humidity,
                          const String& timeStr, const String& dateStr, 
                          const String& dayStr, const String& locationStr) {
  
  // Fetch CMS content
  Content joke = CMSManager::getJoke();
  Content riddle = CMSManager::getRiddle();
  Content news = CMSManager::getNews();
  
  display.setFullWindow();
  display.firstPage();
  
  do {
    // Clear screen
    display.fillScreen(GxEPD_WHITE);

    // Draw status bar
    statusBar.drawStatusBarIntegrated();

    // Location at top left (RED text)
    display.setFont(&FreeSans9pt7b);
    display.setTextColor(GxEPD_RED);
    display.setCursor(10, 50);
    display.println(locationStr);

    // Weather info in BLACK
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

    // Draw CMS content border
    drawBorderWithLabel("Entertainment", 10, 300, display.width() - 20, 160);

    // Display CMS content
    display.setFont(&FreeSans9pt7b);
    
    int y = 320;
    
    // Joke
    if (joke.title.length() > 0) {
        display.setTextColor(GxEPD_RED);
        display.setCursor(20, y);
        display.print("Joke: ");
        display.setTextColor(GxEPD_BLACK);
        display.println(joke.body);
        y += 30;
    }

    // Riddle
    if (riddle.title.length() > 0) {
        display.setTextColor(GxEPD_RED);
        display.setCursor(20, y);
        display.print(riddle.theme + " Riddle: ");
        display.setTextColor(GxEPD_BLACK);
        display.println(riddle.body);
        y += 30;
    }

    // News
    if (news.title.length() > 0) {
        display.setTextColor(GxEPD_RED);
        display.setCursor(20, y);
        display.print(news.theme + " News: ");
        display.setTextColor(GxEPD_BLACK);
        display.println(news.title);

    }
  } while (display.nextPage());
  
  Serial.println("📺 Weather display with integrated status bar and CMS content completed");
}
