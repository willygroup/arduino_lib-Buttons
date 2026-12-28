/*
 * Buttons.cpp - Simple anti-bounce for buttons
 * Created by willygroup, 2013-11-12
 * Refactored 2026
 */

#include "Buttons.h"

Buttons::Buttons(uint8_t pin, unsigned long debounce, uint8_t mode)
{
    _pin = pin;
    _debounce = debounce;
    _mode = mode;

    // When using INPUT_PULLUP, the button connected to GND reads LOW when pressed
    _pressedState = (_mode == INPUT_PULLUP) ? LOW : HIGH;

    // Set initial idle state (opposite of pressed state)
    _buttonState = !_pressedState;
    _lastButtonState = !_pressedState;
    _lastDebounceTime = 0;
}

void Buttons::begin()
{
    pinMode(_pin, _mode);
}

void Buttons::setDebounce(unsigned long debounce)
{
    _debounce = debounce;
}

bool Buttons::readValue()
{
    uint8_t reading = digitalRead(_pin);

    // If the switch changed, due to noise or pressing, reset the debouncing timer
    if (reading != _lastButtonState)
    {
        _lastDebounceTime = millis();
    }

    bool pressedEvent = false;

    // Whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state
    if ((millis() - _lastDebounceTime) > _debounce)
    {
        // If the button state has changed
        if (reading != _buttonState)
        {
            _buttonState = reading;

            // Trigger event only when transitioning into the pressed state
            if (_buttonState == _pressedState)
            {
                pressedEvent = true;
            }
        }
    }

    // Save the reading for the next loop iteration
    _lastButtonState = reading;

    return pressedEvent;
}

bool Buttons::isPressed()
{
    // Update the debounced state first so isPressed() works standalone too
    readValue();
    return (_buttonState == _pressedState);
}
