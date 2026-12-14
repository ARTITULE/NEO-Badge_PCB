

#include <Arduino.h>

#include "display.h"
#include "button.h"
#include "animations.h"

#define BUTTON_PIN PD0
#define EMOJI_ANIMATION_PLAY_SPEED_MS 200
#define EMOJI_ANIMATION_FRAME_COUNT 24
#define EMOJI_ANIMATION_COUNT 9

void blink();
void iterate();
void emojiAnimation();

void setup() {

    displayBegin();
    buttonBegin(BUTTON_PIN);

    displayClear();

}

void loop() {

    blink();

    iterate();

    emojiAnimation();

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

    int8_t currentAnimation;
    int8_t currentAnimationFrame;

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