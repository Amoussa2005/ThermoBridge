#ifndef THERMOBRIDGE_LCD_DISPLAY_H
#define THERMOBRIDGE_LCD_DISPLAY_H

// Starts the I2C bus and initializes the PCF8574-backed character LCD.
// Returns false if no LCD backpack responds at the configured address.
bool beginLCD();

// Shows the calculated temperature and NTC resistance.
void showMeasurementOnLCD(float temperatureC, float resistanceOhms);

// Shows a short two-line status/error message.
void showLCDMessage(const char* line1, const char* line2);

#endif // THERMOBRIDGE_LCD_DISPLAY_H
