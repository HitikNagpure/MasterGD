#pragma once
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include "Weather.h"
#include "DisplayManager.h"

void showWeatherOnDisplay(const String& condition, float outdoorTemp,
    float indoorTemp, float humidity,
    const String& timeStr, const String& dateStr, const String& dayStr, const String& locationStr);
