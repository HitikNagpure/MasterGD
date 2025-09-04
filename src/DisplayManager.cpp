#include "DisplayManager.h"
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans9pt7b.h>

GxEPD2_3C<GxEPD2_750c_Z08, 16> display(GxEPD2_750c_Z08(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY));

void setupPowerEnable() {
  if (POWER_EN_PIN >= 0) {
    pinMode(POWER_EN_PIN, OUTPUT);
    digitalWrite(POWER_EN_PIN, HIGH);
    delay(100);
  }
}

void initDisplay() {
  SPI.begin(PIN_CLK, -1, PIN_MOSI, PIN_CS);
  display.init();
  display.setRotation(0);
  display.setFullWindow();
}

// void showWelcomeMessage() {
//   display.firstPage();
//   do {
//     display.fillScreen(GxEPD_WHITE);

//     // ---- Line 1: "Welcome" ----
//     display.setFont(&FreeSerifBoldItalic24pt7b);
//     display.setTextColor(GxEPD_BLACK);

//     const char* line1 = "Welcome";
//     int16_t x1, y1;
//     uint16_t w1, h1;
//     display.getTextBounds(line1, 0, 0, &x1, &y1, &w1, &h1);

//     int16_t cursorX1 = (display.width() - w1) / 2;
//     int16_t cursorY1 = (display.height() / 2) - 20; // shift up a little

//     display.setCursor(cursorX1, cursorY1);
//     display.print(line1);

//     // ---- Line 2: "Thumbstack Technologies" ----
//     display.setFont(&FreeSerifBoldItalic18pt7b);
//     display.setTextColor(GxEPD_RED);

//     const char* line2 = "Thumbstack Technologies";
//     int16_t x2, y2;
//     uint16_t w2, h2;
//     display.getTextBounds(line2, 0, 0, &x2, &y2, &w2, &h2);

//     int16_t cursorX2 = (display.width() - w2) / 2;
//     int16_t cursorY2 = cursorY1 + h1 + 40; // place below first line

//     display.setCursor(cursorX2, cursorY2);
//     display.print(line2);

//   } while (display.nextPage());
// }


// Store welcome strings in PROGMEM to save RAM
const char WELCOME_LINE1[] PROGMEM = "Powered By";
const char WELCOME_LINE2[] PROGMEM = "Thumbstack Technologies";

void showWelcomeMessage() {
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    // ---- Line 1: "Welcome" ----
    display.setFont(&FreeSansBold12pt7b);  // Using sans font for better readability
    display.setTextColor(GxEPD_BLACK);

    int16_t x1, y1;
    uint16_t w1, h1;
    display.getTextBounds(FPSTR(WELCOME_LINE1), 0, 0, &x1, &y1, &w1, &h1);

    int16_t cursorX1 = (display.width() - w1) / 2;
    int16_t cursorY1 = (display.height() / 2) - 20;

    display.setCursor(cursorX1, cursorY1);
    display.print(FPSTR(WELCOME_LINE1));

    // ---- Line 2: Company name ----
    display.setTextColor(display.epd2.hasColor ? GxEPD_RED : GxEPD_BLACK);

    int16_t x2, y2;
    uint16_t w2, h2;
    display.getTextBounds(FPSTR(WELCOME_LINE2), 0, 0, &x2, &y2, &w2, &h2);

    int16_t cursorX2 = (display.width() - w2) / 2;
    int16_t cursorY2 = cursorY1 + h1 + 20;  // Reduced spacing

    display.setCursor(cursorX2, cursorY2);
    display.print(FPSTR(WELCOME_LINE2));

  } while (display.nextPage());

  // ---- Print to Serial too ----
  Serial.println(F("\n=== Boot Greetings ==="));
  Serial.println(FPSTR(WELCOME_LINE1));
  Serial.println(FPSTR(WELCOME_LINE2));
  Serial.println(F("======================"));
}


