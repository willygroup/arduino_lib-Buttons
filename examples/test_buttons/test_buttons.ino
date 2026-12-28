/*
    Buttons Test

    Simple example that shows how the Buttons library works.
    If you press the button before the bounce time has elapsed,
    the LED won't change state.

    Created 20131112
    By willygroup
    Modified 2026
    By willygroup
*/

#include <Buttons.h>

#define LED 13
#define BUTTON 2
#define BOUNCE_TIME 50

// Use internal pull-up resistor (button wired between pin 2 and GND)
Buttons b1(BUTTON, BOUNCE_TIME, INPUT_PULLUP);

// Alternatively, use standard INPUT with an external pull-down resistor:
// Buttons b1(BUTTON, BOUNCE_TIME, INPUT);

int ledState = LOW;

void setup()
{
    pinMode(LED, OUTPUT);
    digitalWrite(LED, ledState);

    // Initialize button hardware pin
    b1.begin();
}

void loop()
{
    // Edge detection: toggles the LED once per press
    if (b1.readValue())
    {
        ledState = !ledState;
        digitalWrite(LED, ledState);
    }

    // Alternatively, use level detection to keep the LED on while held down:
    // digitalWrite(LED, b1.isPressed() ? HIGH : LOW);
}
