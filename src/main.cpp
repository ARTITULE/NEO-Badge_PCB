

#include <Arduino.h>

#include "display.h"
#include "button.h"
#include "animations.h"
#include "font.h"
#include "functions.h"

#define BUTTON_PIN PD0
#define EMOJI_ANIMATION_PLAY_SPEED_MS 200
#define EMOJI_ANIMATION_FRAME_COUNT 24
#define EMOJI_ANIMATION_COUNT 9
#define TEXT_SCROLL_SPEED_MS 100
#define SCREEN_WIDTH 8
#define SCREEN_HEIGHT 8

void blink();
void iterate();
void emojiAnimation();
void printText(const char* textToPrint, int8_t fontNumber);

const char text[] = "@ARTITULE";

void setup() {

    displayBegin();
    buttonBegin(BUTTON_PIN);

    displayClear();

}

void loop() {

    blink();

    iterate();

    emojiAnimation();

    printText(text, 0);
    printText(text, 1);
    printText(text, 2);

}

void blink() {

    displayClear();
    while (1) {
        static bool frameFlag = false;

        ButtonEvent event = buttonTick();
        if (event == BUTTON_LONG_PRESS) {
            displayClear();
            return;
        }

        static uint32_t flagTimer = millis();
        if (millis() - flagTimer >= 1000) {
            flagTimer = millis();
            frameFlag = !frameFlag;
        }

        if (frameFlag) {
            frameBuffer[0] = 0b10101010;
            frameBuffer[1] = 0b01010101;
            frameBuffer[2] = 0b10101010;
            frameBuffer[3] = 0b01010101;
            frameBuffer[4] = 0b10101010;
            frameBuffer[5] = 0b01010101;
            frameBuffer[6] = 0b10101010;
            frameBuffer[7] = 0b01010101;
        }
        else {
            frameBuffer[0] = 0b00000000;
            frameBuffer[1] = 0b00000000;
            frameBuffer[2] = 0b00000000;
            frameBuffer[3] = 0b00000000;
            frameBuffer[4] = 0b00000000;
            frameBuffer[5] = 0b00000000;
            frameBuffer[6] = 0b00000000;
            frameBuffer[7] = 0b00000000;
        }
        
        displayUpdate();
    }
}

void iterate() {

    int8_t row;
    int8_t col;
    int16_t travelDelay = 210;

    while (1) {

        ButtonEvent event = buttonTick();
        if (event == BUTTON_SHORT_PRESS) {
            travelDelay -= (travelDelay <= 10 ? -200 : 50);
        }
        else if (event == BUTTON_LONG_PRESS) {
            displayClear();
            return;
        }
        
        static uint32_t pixelTimer = millis();
        if (millis() - pixelTimer >= travelDelay) {
            pixelTimer = millis();

            displayClear();

            frameBuffer[row] = (1 << (7 - col));

            col++;

            if (col >= 8) {
                col = 0;
                row++;

                if (row >= 8) {
                    row = 0;
                }
            }
        }
        displayUpdate();
    }
}

void emojiAnimation() {

    int8_t currentAnimation = 0;
    int8_t currentAnimationFrame = 0;

    displayClear();

    while (1) {

        ButtonEvent event = buttonTick();
        const Animations& anim = animations[currentAnimation];
        if (event == BUTTON_SHORT_PRESS) {
            currentAnimation += 1;
            displayClear();
            if (currentAnimation >= EMOJI_ANIMATION_COUNT) {
                currentAnimation = 0;
            }
        }
        else if (event == BUTTON_LONG_PRESS) {
            displayClear();
            return;
        }

        static uint32_t animationTimer = millis();
        if (millis() - animationTimer >= EMOJI_ANIMATION_PLAY_SPEED_MS) {
            animationTimer = millis();
            currentAnimationFrame ++;
            if (currentAnimationFrame >= EMOJI_ANIMATION_FRAME_COUNT) {
                currentAnimationFrame = 0;
            } 
        }

        for (int8_t row = 0; row < 8; row++) {
            frameBuffer[row] = anim.frames[currentAnimationFrame][row];
        }

        displayUpdate();

    }

}

void printText(const char* textToPrint, int8_t fontNumber) {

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

    while (1) {


        ButtonEvent event = buttonTick();
        if (event == BUTTON_SHORT_PRESS) {

        }
        else if (event == BUTTON_LONG_PRESS) {
            displayClear();
            return;
        }

        static uint32_t moveTimer = millis();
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