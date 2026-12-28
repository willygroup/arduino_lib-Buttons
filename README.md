# Buttons

[![Arduino CI](
https:// + github.com/willygroup/arduino_lib-Buttons/actions/workflows/ci.yml/badge.svg)](https://github.com/willygroup/arduino_lib-Buttons/actions)
[![License: MIT](https://shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A lightweight, non-blocking debounce library for Arduino pushbuttons. It filters out mechanical switch bounce using `millis()` without freezing your main loop, supporting both standard `INPUT` (external pull-down) and `INPUT_PULLUP` (internal pull-up) configurations.

## Features

* **Non-blocking:** Uses `millis()` instead of `delay()`, keeping your sketches responsive.
* **Flexible Wiring:** Native support for both `INPUT` and `INPUT_PULLUP` modes.
* **Edge & Level Detection:** Use `readValue()` to trigger an action once per press, or `isPressed()` to check if the button is currently being held down.
* **Cross-Platform:** Compatible with AVR (Uno, Nano, Mega), ESP32, ESP8266, RP2040, and other Arduino-compatible boards.

---

## Installation

### Arduino IDE (Manual ZIP)
1. Download this repository as a `.zip` file.
2. Open the Arduino IDE and navigate to **Sketch** > **Include Library** > **Add .ZIP Library...**
3. Select the downloaded `.zip` file.

### PlatformIO
Add the repository URL to your `platformio.ini` file:
```ini
lib_deps =
    https://github.com.git
```

---

## Wiring Diagrams

### Option A: `INPUT_PULLUP` (Recommended)
No external resistors required. Connect one side of the button to your digital pin and the other side directly to `GND`.

```text
  Arduino
+---------+

|         |
|   Pin 2 o-------+

|         |       |
|         |      | |  Pushbutton
|         |      | |
|         |       |
|     GND o-------+

|         |
+---------+
```

### Option B: `INPUT` (External Pull-Down Resistor)
Connect one side of the button to `5V` (or `3.3V`), and the other side to your digital pin along with a `10kΩ` resistor connected to `GND`.

```text
  Arduino
+---------+

|         |
|      5V o-------+

|         |       |
|         |      | |  Pushbutton
|         |      | |
|         |       |
|   Pin 2 o-------+-------[ 10kΩ ]-------+

|         |                              |
|     GND o------------------------------+

|         |
+---------+
```

---

## Usage Examples

### Basic LED Toggle (`INPUT_PULLUP`)
```cpp
#include <Buttons.h>

#define LED_PIN 13
#define BUTTON_PIN 2

// Initialize button on pin 2, 50ms debounce, using internal pull-up resistor
Buttons btn(BUTTON_PIN, 50, INPUT_PULLUP);

bool ledState = LOW;

void setup() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, ledState);
    
    // Always call begin() in setup()
    btn.begin();
}

void loop() {
    if (btn.readValue()) {
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState);
    }
}
```

### Hold Detection (`isPressed()`)
```cpp
#include <Buttons.h>

Buttons btn(2, 50, INPUT_PULLUP);

void setup() {
    pinMode(13, OUTPUT);
    btn.begin();
}

void loop() {
    // Keep LED turned on as long as the button is held down
    if (btn.isPressed()) {
        digitalWrite(13, HIGH);
    } else {
        digitalWrite(13, LOW);
    }
}
```

### Multiple Buttons
```cpp
#include <Buttons.h>

Buttons btnUp(2, 50, INPUT_PULLUP);
Buttons btnDown(3, 50, INPUT_PULLUP);

int counter = 0;

void setup() {
    Serial.begin(9600);
    btnUp.begin();
    btnDown.begin();
}

void loop() {
    if (btnUp.readValue()) {
        counter++;
        Serial.println(counter);
    }

    if (btnDown.readValue()) {
        counter--;
        Serial.println(counter);
    }
}
```

---

## API Reference

### Constructor
```cpp
Buttons(uint8_t pin, unsigned long debounce = 50, uint8_t mode = INPUT);
```
* **`pin`**: The Arduino digital pin connected to the button.
* **`debounce`** *(optional)*: Debounce time in milliseconds. Defaults to `50`.
* **`mode`** *(optional)*: `INPUT` (active `HIGH`) or `INPUT_PULLUP` (active `LOW`). Defaults to `INPUT`.

### Methods
* **`void begin()`**
  Configures the pin hardware mode (`pinMode`). Must be called inside `setup()`.
* **`bool readValue()`**
  Polls and debounces the button. Returns `true` once when a valid press transition is detected, and `false` otherwise.
* **`bool isPressed()`**
  Returns `true` continuously while the debounced button is held down, and `false` when released. Can be called standalone without `readValue()`.
* **`void setDebounce(unsigned long debounce)`**
  Updates the debounce delay time in milliseconds at runtime.

---

## Local Development & Testing

A `Makefile` is included to validate library compliance and compile examples locally via terminal using `arduino-cli` and `arduino-lint`.

### Available Commands
* **`make setup`**: Installs `arduino-cli` and `arduino-lint` locally into `./bin` (if not already present in system `PATH`) and downloads the `arduino:avr` and `esp32:esp32` cores.
* **`make`** (or `make all`): Runs `arduino-lint` and compiles all examples for Arduino Uno.
* **`make lint`**: Validates library structure, `library.properties`, and `keywords.txt` compliance.
* **`make compile-avr`**: Compiles all examples for Arduino Uno (`arduino:avr:uno`).
* **`make compile-esp32`**: Compiles all examples for ESP32 (`esp32:esp32:esp32`).
* **`make compile-all`**: Compiles all examples across both AVR and ESP32 platforms.
* **`make clean`**: Removes temporary local build directories.

### Quick Examples
```bash
# First-time setup (installs local CLI tools and board cores)
make setup

# Run full validation (lint + compile for both Uno and ESP32)
make lint compile-all

# Test compilation on a different board
make compile-avr FQBN_AVR=arduino:avr:nano
```

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
