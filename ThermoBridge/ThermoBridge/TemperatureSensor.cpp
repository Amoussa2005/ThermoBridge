#include "TemperatureSensor.h"
#include "Config.h"

#include <Arduino.h>

float readAmplifierVoltage() {
  uint32_t voltageSumMilliVolts = 0;

  for (uint8_t i = 0; i < ADC_SAMPLES; ++i) {
    voltageSumMilliVolts += analogReadMilliVolts(ADC_PIN);
    delayMicroseconds(ADC_SAMPLE_DELAY_US);
  }

  const float averageMilliVolts =
      voltageSumMilliVolts / static_cast<float>(ADC_SAMPLES);

  return averageMilliVolts / 1000.0f;
}
