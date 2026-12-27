#include "Thermistor.h"
#include "Config.h"

#include <math.h>

float calculateNTCResistance(float amplifierVoltage) {
  if (!isfinite(amplifierVoltage) || AMPLIFIER_GAIN <= 0.0f ||
      BRIDGE_VCC <= 0.0f || BRIDGE_R1_OHMS <= 0.0f) {
    return NAN;
  }

  // Right bridge midpoint: two equal 10 kOhm resistors across the supply.
  const float rightVoltage = BRIDGE_VCC / 2.0f;

  // Circuit polarity verified for this project:
  // Vamp = Vref + Gain * (Vright - Vleft)
  const float leftVoltage =
      rightVoltage - ((amplifierVoltage - AMPLIFIER_VREF) / AMPLIFIER_GAIN);

  if (!isfinite(leftVoltage) || leftVoltage <= 0.0f ||
      leftVoltage >= BRIDGE_VCC) {
    return NAN;
  }

  // Left divider: Vleft = VCC * R_NTC / (R1 + R_NTC)
  const float resistance =
      BRIDGE_R1_OHMS * leftVoltage / (BRIDGE_VCC - leftVoltage);

  if (!isfinite(resistance) || resistance <= 0.0f) {
    return NAN;
  }

  return resistance;
}

float calculateTemperatureC(float resistanceOhms) {
  if (!isfinite(resistanceOhms) || resistanceOhms <= 0.0f ||
      NTC_R0_OHMS <= 0.0f || NTC_BETA_K <= 0.0f ||
      NTC_REFERENCE_TEMP_K <= 0.0f) {
    return NAN;
  }

  // Beta equation:
  // 1/T = 1/T0 + (1/B) * ln(R/R0)
  const float inverseTemperatureK =
      (1.0f / NTC_REFERENCE_TEMP_K) +
      (logf(resistanceOhms / NTC_R0_OHMS) / NTC_BETA_K);

  if (!isfinite(inverseTemperatureK) || inverseTemperatureK <= 0.0f) {
    return NAN;
  }

  const float temperatureK = 1.0f / inverseTemperatureK;
  const float temperatureC = temperatureK - 273.15f;

  return isfinite(temperatureC) ? temperatureC : NAN;
}
