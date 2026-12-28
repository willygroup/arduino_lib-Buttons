# Configuration
FQBN_AVR         ?= arduino:avr:uno
FQBN_ESP32       ?= esp32:esp32:esp32
ESP32_URL        ?= https://githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
EXAMPLES         := $(wildcard examples/*)

# Install scripts URLs
CLI_INSTALL_URL  := https://githubusercontent.com/arduino/arduino-cli/master/install.sh
LINT_INSTALL_URL := https://githubusercontent.com/arduino/arduino-lint/main/etc/install.sh

# Local bin directory
BIN_DIR          := $(CURDIR)/bin
export PATH      := $(BIN_DIR):$(PATH)

# Tools (uses local ./bin if present, otherwise falls back to system PATH)
ARDUINO_CLI      ?= arduino-cli
ARDUINO_LINT     ?= arduino-lint

.PHONY: all install-tools setup lint compile-avr compile-esp32 compile-all clean help

# Default target: run lint and compile for AVR
all: lint compile-avr

# Download arduino-cli and arduino-lint locally into ./bin if not installed
install-tools:
	@mkdir -p $(BIN_DIR)
	@if ! command -v $(ARDUINO_CLI) >/dev/null 2>&1; then \
		echo "==> Installing arduino-cli into $(BIN_DIR)..."; \
		curl -fsSL $(CLI_INSTALL_URL) | BINDIR=$(BIN_DIR) sh; \
	else \
		echo "==> arduino-cli already available: $$(command -v $(ARDUINO_CLI))"; \
	fi
	@if ! command -v $(ARDUINO_LINT) >/dev/null 2>&1; then \
		echo "==> Installing arduino-lint into $(BIN_DIR)..."; \
		curl -fsSL $(LINT_INSTALL_URL) | BINDIR=$(BIN_DIR) sh; \
	else \
		echo "==> arduino-lint already available: $$(command -v $(ARDUINO_LINT))"; \
	fi

# Install tools and required cores for local compilation
setup: install-tools
	@echo "==> Installing Arduino cores..."
	$(ARDUINO_CLI) core update-index
	$(ARDUINO_CLI) core install arduino:avr
	$(ARDUINO_CLI) core install esp32:esp32 --additional-urls $(ESP32_URL)

# Check library structure and metadata
lint:
	@echo "==> Running Arduino Lint..."
	$(ARDUINO_LINT) --compliance strict --library-manager false

# Compile all examples for Arduino Uno (AVR)
compile-avr:
	@echo "==> Compiling examples for $(FQBN_AVR)..."
	@for example in $(EXAMPLES); do \
		echo "Building $$example..."; \
		$(ARDUINO_CLI) compile --fqbn $(FQBN_AVR) --warnings all --library . $$example || exit 1; \
	done

# Compile all examples for ESP32
compile-esp32:
	@echo "==> Compiling examples for $(FQBN_ESP32)..."
	@for example in $(EXAMPLES); do \
		echo "Building $$example..."; \
		$(ARDUINO_CLI) compile --fqbn $(FQBN_ESP32) --warnings all --library . $$example || exit 1; \
	done

# Compile on all supported platforms
compile-all: compile-avr compile-esp32

# Remove temporary build directories
clean:
	@echo "==> Cleaning temporary build files..."
	@find examples -type d -name "build" -exec rm -rf {} +

# Show available commands
help:
	@echo "Available targets:"
	@echo "  make setup         - Install CLI tools locally (./bin) and required cores"
	@echo "  make lint          - Run arduino-lint strict checks"
	@echo "  make compile-avr   - Compile all examples for Arduino Uno"
	@echo "  make compile-esp32 - Compile all examples for ESP32"
	@echo "  make compile-all   - Compile all examples for both AVR and ESP32"
	@echo "  make clean         - Remove temporary build artifacts"
