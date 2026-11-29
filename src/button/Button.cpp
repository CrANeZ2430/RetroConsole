#include "Button.hpp"

constexpr uint32_t DEBOUNCE_DELAY = 50;

bool readButton(Button* btn) {
    const int reading = digitalRead(btn->pin);
    bool pressedEvent = false;

    if (reading != btn->lastRawStatus) {
        btn->lastDebounceTime = millis();
    }

    if ((millis() - btn->lastDebounceTime) > DEBOUNCE_DELAY) {
        if (reading != btn->currentBtnState) {
            btn->currentBtnState = reading;

            if (btn->currentBtnState == HIGH) {
                pressedEvent = true;
            }
        }
    }

    btn->lastRawStatus = reading;
    return pressedEvent;
}