#ifndef THERMOBRIDGE_TEMPERATURE_SENSOR_H
#define THERMOBRIDGE_TEMPERATURE_SENSOR_H

// Reads the filtered LM324 output connected to the ESP32 ADC.
// Returns volts. The ESP32 ADC calibration is used by analogReadMilliVolts().
float readAmplifierVoltage();

#endif // THERMOBRIDGE_TEMPERATURE_SENSOR_H
