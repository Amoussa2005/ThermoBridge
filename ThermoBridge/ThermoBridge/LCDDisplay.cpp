#include "LCDDisplay.h"
#include "Config.h"

#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// Common PCF8574 backpack pin mapping:
// P0=RS, P1=RW, P2=EN, P3=Backlight, P4..P7=LCD D4..D7.
namespace {
constexpr uint8_t PIN_RS = 0x01;
constexpr uint8_t PIN_RW = 0x02;
constexpr uint8_t PIN_ENABLE = 0x04;
constexpr uint8_t PIN_BACKLIGHT = 0x08;

constexpr uint8_t LCD_COMMAND = 0x00;
constexpr uint8_t LCD_DATA = PIN_RS;

bool lcdAvailable = false;
uint8_t backlightState = PIN_BACKLIGHT;

void expanderWrite(uint8_t value) {
  Wire.beginTransmission(LCD_I2C_ADDRESS);
  Wire.write(value | backlightState);
  Wire.endTransmission();
}

void pulseEnable(uint8_t value) {
  expanderWrite(value | PIN_ENABLE);
  delayMicroseconds(1);
  expanderWrite(value & static_cast<uint8_t>(~PIN_ENABLE));
  delayMicroseconds(50);
}

// Sends one 4-bit nibble in the upper four data bits.
void writeNibble(uint8_t nibble, uint8_t mode) {
  const uint8_t value = (nibble & 0xF0) | mode;
  expanderWrite(value);
  pulseEnable(value);
}

void sendByte(uint8_t value, uint8_t mode) {
  writeNibble(value & 0xF0, mode);
  writeNibble(static_cast<uint8_t>(value << 4), mode);
}

void command(uint8_t value) {
  sendByte(value, LCD_COMMAND);
  if (value == 0x01 || value == 0x02) {
    delay(2);  // Clear/home commands need extra execution time.
  }
}

void writeCharacter(char value) {
  sendByte(static_cast<uint8_t>(value), LCD_DATA);
}

void setCursor(uint8_t column, uint8_t row) {
  // Standard HD44780 DDRAM offsets for 16x2 and 20x4 displays.
  static const uint8_t rowOffsets[] = {0x00, 0x40, 0x14, 0x54};

  if (row >= LCD_ROWS || column >= LCD_COLUMNS) {
    return;
  }

  command(static_cast<uint8_t>(0x80 | (rowOffsets[row] + column)));
}

void printLine(uint8_t row, const char* text) {
  if (text == nullptr || row >= LCD_ROWS) {
    return;
  }

  setCursor(0, row);
  const size_t length = strlen(text);

  for (uint8_t column = 0; column < LCD_COLUMNS; ++column) {
    const char character = (column < length) ? text[column] : ' ';
    writeCharacter(character);
  }
}

void initializeLCDController() {
  delay(50);

  // HD44780 initialization sequence for 4-bit operation.
  writeNibble(0x30, LCD_COMMAND);
  delay(5);
  writeNibble(0x30, LCD_COMMAND);
  delayMicroseconds(150);
  writeNibble(0x30, LCD_COMMAND);
  delayMicroseconds(150);
  writeNibble(0x20, LCD_COMMAND);

  command(0x28);  // 4-bit, 2-line mode, 5x8 font
  command(0x08);  // Display off
  command(0x01);  // Clear display
  command(0x06);  // Increment cursor, no display shift
  command(0x0C);  // Display on, cursor off, blink off
}
}  // namespace

bool beginLCD() {
  if (!Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN, LCD_I2C_FREQUENCY)) {
    lcdAvailable = false;
    return false;
  }

  Wire.beginTransmission(LCD_I2C_ADDRESS);
  if (Wire.endTransmission() != 0) {
    lcdAvailable = false;
    return false;
  }

  lcdAvailable = true;
  initializeLCDController();
  showLCDMessage("ThermoBridge", "Starting...");
  return true;
}

void showMeasurementOnLCD(float temperatureC, float resistanceOhms) {
  if (!lcdAvailable) {
    return;
  }

  if (!isfinite(temperatureC) || !isfinite(resistanceOhms) ||
      resistanceOhms <= 0.0f) {
    showLCDMessage("Invalid reading", "Check sensor");
    return;
  }

  char line1[24];
  char line2[24];

  // The display routine pads or truncates each line to the configured width.
  snprintf(line1, sizeof(line1), "Temp:%6.2f C", temperatureC);
  snprintf(line2, sizeof(line2), "NTC:%6.2f kOhm", resistanceOhms / 1000.0f);

  printLine(0, line1);
  if (LCD_ROWS > 1) {
    printLine(1, line2);
  }
}

void showLCDMessage(const char* line1, const char* line2) {
  if (!lcdAvailable) {
    return;
  }

  printLine(0, line1 != nullptr ? line1 : "");
  if (LCD_ROWS > 1) {
    printLine(1, line2 != nullptr ? line2 : "");
  }
}
