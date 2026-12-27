#ifndef THERMOBRIDGE_THERMISTOR_H
#define THERMOBRIDGE_THERMISTOR_H

// Convert the measured amplifier output voltage into NTC resistance.
// Returns NAN if the calculated bridge voltage is outside its valid range.
float calculateNTCResistance(float amplifierVoltage);

// Convert NTC resistance into degrees Celsius using the Beta equation.
// Returns NAN for an invalid resistance or invalid calculation.
float calculateTemperatureC(float resistanceOhms);

#endif // THERMOBRIDGE_THERMISTOR_H
