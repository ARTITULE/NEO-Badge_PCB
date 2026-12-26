#include "functions.h"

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

ButtonEvent printText(const char* textToPrint, int8_t fontNumber) {

    const char* text = textToPrint;

    uint16_t fullOffset = 0;
    uint8_t textLength = 0;
    for (uint8_t counter = 0; text[counter] != '\0'; counter++) {
        textLength++;
    }
    uint16_t stringFullLength = textLength * 6 - 1 + SCREEN_WIDTH;

    if (fontNumber >= fontCount || fontNumber < 0) {
        fontNumber = 0;
    }
    const Fonts font = fonts[fontNumber];

    uint32_t moveTimer = millis();

    while (1) {


        ButtonEvent event = buttonTick();
        if (event == BUTTON_SHORT_PRESS) {
            return BUTTON_SHORT_PRESS;
        }
        else if (event == BUTTON_DOUBLE_PRESS) {
            return BUTTON_DOUBLE_PRESS;
        }
        else if (event == BUTTON_LONG_PRESS) {
            displayClear();
            return BUTTON_LONG_PRESS;
        }

        if (millis() - moveTimer >= TEXT_SCROLL_SPEED_MS) {
            moveTimer = millis();
            fullOffset++;
        }
        if (fullOffset >= stringFullLength) {
            fullOffset = 0;
        }


        displayClear();

        for (int8_t i = 0; text[i] != '\0'; i++) {
            drawChar(text[i], font,  i * (5 + 1) - fullOffset + SCREEN_WIDTH);
        }

        displayUpdate();
    };
}