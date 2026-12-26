#pragma once
#include <Arduino.h>

struct Fonts {
    const uint8_t (*font)[5];
};

extern const Fonts fonts[];

extern const uint8_t fontCount;