#pragma once
#include <GxEPD2_3C.h>
#include <SPI.h>
#include <Fonts/FreeMonoBold9pt7b.h>

// ---- E-Paper Pins ----
const int PIN_CS  = 5;
const int PIN_DC  = 26;
const int PIN_RST = 25;
const int PIN_BUSY= 27;
const int PIN_CLK = 18;
const int PIN_MOSI= 23;
const int POWER_EN_PIN = 33; // -1 if unused

// ---- Display type ----
extern GxEPD2_3C<GxEPD2_750c_Z08, 16> display;

void setupPowerEnable();
void initDisplay();
void showWelcomeMessage();

