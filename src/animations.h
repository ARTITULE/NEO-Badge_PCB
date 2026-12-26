#pragma once
#include <Arduino.h>

extern const uint8_t heartAnim[][8];
extern const uint8_t smileAnim[][8];
extern const uint8_t fireAnim[][8];
extern const uint8_t skullAnim[][8];
extern const uint8_t partyPopperAnim[][8];
extern const uint8_t sparklesAnim[][8];
extern const uint8_t snowAnim[][8];
extern const uint8_t snow1pxAnim[][8];
extern const uint8_t shootingStarAnim[][8];

struct Animations {
    const uint8_t (*frames)[8];
};
extern const Animations animations[];
extern const Animations startupAnimations[];