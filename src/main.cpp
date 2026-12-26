

#include <Arduino.h>

#include "display.h"
#include "button.h"
#include "animations.h"
#include "font.h"
#include "functions.h"
#include "config.h"


void blink();
void iterate();
void emojiAnimation();
void entropy();
void textMode(const char* const textArray[], const uint8_t textCount);

const char* const texts[] = {
    "Neo_Badge_PCB",
    "by @ARTITULE",
    "See you!"
};

const uint8_t textCount = sizeof(texts) / sizeof(texts[0]);

void setup() {

    displayBegin();
    buttonBegin(BUTTON_PIN);

    startupAnimation();

    displayClear();

}

void loop() {

    textMode(texts, textCount);

    entropy();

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
    uint16_t travelDelay = 210;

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



void entropy() {

    static uint16_t periods[SCREEN_HEIGHT][SCREEN_WIDTH];
    for (uint8_t i = 0; i < SCREEN_HEIGHT; i++) {
        for (uint8_t j = 0; j < SCREEN_WIDTH; j++) {
            periods[i][j] = random(950,1000);
        }
    }

    uint32_t startTime = millis();
    uint32_t updateTimer = millis();

    while (1) {

        ButtonEvent event = buttonTick();
        if (event == BUTTON_SHORT_PRESS) {
            startTime = millis();

        }
        else if (event == BUTTON_LONG_PRESS) {
            displayClear();
            return;
        }

        if (millis() - updateTimer >= 10) {
            updateTimer = millis();        
            displayClear();
            uint32_t elapsedTime = millis() - startTime;
            for (int8_t i = 0; i < SCREEN_HEIGHT; i++) {
                for (int8_t j = 0; j < SCREEN_WIDTH; j++) {
                    
                    if (elapsedTime % periods[i][j] < periods[i][j] / 2) {
                        frameBuffer[i] |= (1 << (SCREEN_WIDTH - (j + 1)));
                    }
                }
            }
        }

        displayUpdate();
    }

}

void textMode(const char* const textArray[], const uint8_t textCount) {

    if (textCount == 0) {
        return;
    }

    static uint8_t textIndex = 0;
    static uint8_t fontIndex = 0;

    while (1) {
        
        ButtonEvent returnedEvent = printText(textArray[textIndex], fontIndex);
        if (returnedEvent == BUTTON_SHORT_PRESS) {
            textIndex = (textIndex + 1) % textCount;
        }
        else if (returnedEvent == BUTTON_DOUBLE_PRESS) {
            fontIndex = (fontIndex + 1) % fontCount;
        }
        else if (returnedEvent == BUTTON_LONG_PRESS) {
            displayClear();
            return;
        }
    
    }
    
}