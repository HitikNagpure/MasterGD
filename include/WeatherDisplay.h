#pragma once
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include "Weather.h"
#include "DisplayManager.h"
#include "CMSManager.h"

// Helper function to draw a border with label
void drawBorderWithLabel(const char* label, int x, int y, int w, int h);

// Main display function for weather and CMS content
void showWeatherOnDisplay(const String& condition, float outdoorTemp,
    float indoorTemp, float humidity,
    const String& timeStr, const String& dateStr, const String& dayStr, const String& locationStr);
