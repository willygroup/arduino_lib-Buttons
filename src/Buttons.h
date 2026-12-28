/*
 * Buttons.h - Simple anti-bounce for buttons
 * Created by willygroup, 2013-11-12
 * Refactored 2026
 */

#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>

#define DEFAULT_BOUNCE_TIME 50

class Buttons
{
public:
    /**
     * @brief Construct a new Buttons object
     * @param pin Arduino pin connected to the button
     * @param debounce Debounce time in milliseconds (default: 50ms)
     * @param mode Pin mode: INPUT or INPUT_PULLUP (default: INPUT)
     */
    Buttons(uint8_t pin, unsigned long debounce = DEFAULT_BOUNCE_TIME, uint8_t mode = INPUT);

    /**
     * @brief Initialize the button pin mode. Call this inside setup()
     */
    void begin();

    /**
     * @brief Read and debounce the button state (edge detection)
     * @return true once when the button is pressed, false otherwise
     */
    bool readValue();

    /**
     * @brief Check if the button is currently being held down (level detection)
     * @return true while the debounced button state is pressed, false otherwise
     */
    bool isPressed();

    /**
     * @brief Update the debounce delay time
     * @param debounce New debounce time in milliseconds
     */
    void setDebounce(unsigned long debounce);

private:
    uint8_t _pin;                    // Arduino pin connected to the button
    uint8_t _mode;                   // Pin mode (INPUT or INPUT_PULLUP)
    uint8_t _pressedState;           // Logic level representing a pressed button (HIGH or LOW)
    uint8_t _buttonState;            // Current confirmed debounced state
    uint8_t _lastButtonState;        // Previous raw reading from the input pin
    unsigned long _lastDebounceTime; // Last time the output pin was toggled
    unsigned long _debounce;         // Debounce time in milliseconds
};

#endif
