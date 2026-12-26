#include "functions.h"
#include "font.h"
#include "display.h"

void drawChar(char c, const Fonts& font, int8_t xOffset) {

    if (c < 0x20 || c > 0x7E) {
        return;
    }

    uint8_t charIndex = c - 0x20;

    for (uint8_t column = 0; column < 5; column++) {
        uint8_t columnData = font.font[charIndex][column];
        int8_t screenColumn = column + xOffset;

        if (screenColumn < 0 || screenColumn > 7) {
            continue;
        }

        for (uint8_t row = 0; row < 8; row++) {
            if (columnData & (1 << row)) {
                frameBuffer[row] |= (1 << (7 - screenColumn));
            }
        }
    }
}