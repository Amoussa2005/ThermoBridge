#ifndef THERMOBRIDGE_CONFIG_H
#define THERMOBRIDGE_CONFIG_H

#include <Arduino.h>

// ============================================================
// ESP32 ADC INPUT
// ============================================================
constexpr uint8_t ADC_PIN = 34;
constexpr uint8_t ADC_RESOLUTION_BITS = 12;
constexpr uint8_t ADC_SAMPLES = 64;
constexpr uint16_t ADC_SAMPLE_DELAY_US = 200;
constexpr uint32_t MEASUREMENT_INTERVAL_MS = 500;

// ============================================================
// I2C LCD CONFIGURATION
// Default: 16x2 LCD with a common PCF8574 I2C backpack.
// Common I2C addresses are 0x27 and 0x3F.
// ============================================================
constexpr uint8_t LCD_I2C_ADDRESS = 0x27;
constexpr uint8_t LCD_SDA_PIN = 21;
constexpr uint8_t LCD_SCL_PIN = 22;
constexpr uint8_t LCD_COLUMNS = 16;
constexpr uint8_t LCD_ROWS = 2;
constexpr uint32_t LCD_I2C_FREQUENCY = 100000;

// ============================================================
// WHEATSTONE BRIDGE
// These are the nominal values used by the current circuit.
// Update VCC / R1 if you measure different actual values.
// ============================================================
constexpr float BRIDGE_VCC = 5.0f;
constexpr float BRIDGE_R1_OHMS = 10000.0f;  // Upper-left bridge resistor

// ============================================================
// INSTRUMENTATION AMPLIFIER
// Confirmed circuit equation:
// Vamp = Vref + Gain * (Vright - Vleft)
// ============================================================
constexpr float AMPLIFIER_VREF = 1.6f;
constexpr float AMPLIFIER_GAIN = 3.0f;

// ============================================================
// NTC THERMISTOR
// Beta is provisional until the exact thermistor datasheet is known.
// ============================================================
constexpr float NTC_R0_OHMS = 10000.0f;  // Nominal resistance at 25 C
constexpr float NTC_REFERENCE_TEMP_K = 298.15f;  // 25 C in Kelvin
constexpr float NTC_BETA_K = 3950.0f;    // Assumed Beta coefficient

#endif // THERMOBRIDGE_CONFIG_H
