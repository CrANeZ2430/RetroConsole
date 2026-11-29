#pragma once

#include <Arduino.h>

struct Button {
    uint8_t pin;
    uint8_t lastRawStatus;
    uint8_t currentBtnState;
    uint32_t lastDebounceTime;
};

bool readButton(Button* btn);