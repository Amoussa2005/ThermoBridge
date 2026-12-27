#include <Arduino.h>
#include <math.h>

#include "Config.h"
#include "TemperatureSensor.h"
#include "Thermistor.h"
#include "LCDDisplay.h"

namespace {
bool lcdReady = false;
uint32_t lastMeasurementTime = 0;

void printMeasurementToSerial(float amplifierVoltage,
                              float resistanceOhms,
                              float temperatureC) {
  if (isfinite(resistanceOhms) && isfinite(temperatureC)) {
    Serial.print("Amplifier_V:");
    Serial.print(amplifierVoltage, 3);

    Serial.print(",NTC_kOhm:");
    Serial.print(resistanceOhms / 1000.0f, 3);

    Serial.print(",Temperature_C:");
    Serial.println(temperatureC, 2);
  } else {
    Serial.print("Invalid_Measurement,Amplifier_V:");
    Serial.println(amplifierVoltage, 3);
  }
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(500);

  analogReadResolution(ADC_RESOLUTION_BITS);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);

  Serial.println();
  Serial.println("================================");
  Serial.println("          ThermoBridge          ");
  Serial.println(" ESP32 + Wheatstone Bridge + NTC");
  Serial.println("================================");

  lcdReady = beginLCD();

  if (lcdReady) {
    Serial.println("I2C LCD initialized successfully.");
  } else {
    Serial.println("WARNING: LCD not detected.");
    Serial.println("Check LCD power, SDA/SCL, and LCD_I2C_ADDRESS.");
    Serial.println("Temperature readings will continue on Serial.");
  }
}

void loop() {
  const uint32_t now = millis();

  if (now - lastMeasurementTime < MEASUREMENT_INTERVAL_MS) {
    return;
  }
  lastMeasurementTime = now;

  // 1. Read the filtered amplifier output voltage.
  const float amplifierVoltage = readAmplifierVoltage();

  // 2. Recover the NTC resistance from the bridge/amplifier equation.
  const float resistanceOhms = calculateNTCResistance(amplifierVoltage);

  // 3. Convert the NTC resistance into temperature.
  const float temperatureC = calculateTemperatureC(resistanceOhms);

  // 4. Keep the Serial output compatible with the previous project format.
  printMeasurementToSerial(amplifierVoltage, resistanceOhms, temperatureC);

  // 5. Refresh the LCD only when a new measurement is available.
  if (lcdReady) {
    showMeasurementOnLCD(temperatureC, resistanceOhms);
  }
}
