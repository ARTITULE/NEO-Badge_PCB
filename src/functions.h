#pragma once
#include <Arduino.h>
#include "font.h"
#include "display.h"
#include "config.h"
#include "button.h"
#include "animations.h"

extern void drawChar(char c, const Fonts& font, int8_t xOffset);
ButtonEvent printText(const char* textToPrint, int8_t fontNumber);
extern void startupAnimation();