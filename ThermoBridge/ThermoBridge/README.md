# ThermoBridge

An ESP32-based temperature measurement project using a quarter Wheatstone bridge, a 10 kOhm NTC thermistor, an LM324 instrumentation amplifier, an RC low-pass filter, and an I2C character LCD.

## 1. Project structure

```text
ThermoBridge/
├── ThermoBridge.ino
├── Config.h
├── TemperatureSensor.h
├── TemperatureSensor.cpp
├── Thermistor.h
├── Thermistor.cpp
├── LCDDisplay.h
├── LCDDisplay.cpp
└── README.md
```

## 2. Default LCD assumption

This project is configured for a **16x2 character LCD with a PCF8574 I2C backpack**. The LCD driver is included in the project and does not require a separate `LiquidCrystal_I2C` library.

The code assumes the common backpack mapping:

- P0 = RS
- P1 = RW
- P2 = Enable
- P3 = Backlight
- P4..P7 = LCD D4..D7

Common I2C addresses are `0x27` and `0x3F`. The default is `0x27`.

If your LCD is 20x4, change `LCD_COLUMNS` to `20` and `LCD_ROWS` to `4` in `Config.h`. The driver includes the standard HD44780 row offsets for 20x4 displays as well.

If your LCD has a different backpack pin mapping, the low-level mapping constants in `LCDDisplay.cpp` will need to be adapted.

## 3. Wiring

### ESP32 to I2C LCD backpack

| LCD backpack | ESP32 |
|---|---|
| GND | GND |
| VCC | 5V supply, if required by your LCD module |
| SDA | GPIO 21 (through a suitable I2C level shifter when the bus is pulled up to 5V) |
| SCL | GPIO 22 (through a suitable I2C level shifter when the bus is pulled up to 5V) |

**ESP32 GPIOs are not 5V tolerant.** Many I2C LCD backpacks powered from 5V pull SDA and SCL up to 5V. Do not connect those 5V-pulled signals directly to the ESP32. Use a bidirectional I2C logic-level shifter, or power the LCD/backpack from 3.3V only if your particular module operates reliably at that voltage and its bus pull-ups are consequently at 3.3V.

### Existing temperature measurement circuit

Keep the existing bridge, LM324 amplifier, and RC filter wiring unchanged:

- LM324 instrumentation-amplifier output -> 10 kOhm series resistor -> filtered node.
- 10 uF filter capacitor from the filtered node to GND.
- Filtered node (the voltage across the capacitor) -> ESP32 GPIO 34.
- ESP32 GND, LM324 GND, and bridge supply GND must be common.

The LM324/RC-filter output connected to GPIO34 must always remain within the ESP32 ADC input range and must never exceed 3.3V.

## 4. Arduino IDE setup

1. Open Arduino IDE.
2. Make sure the ESP32 Arduino board package is installed.
3. Copy the complete `ThermoBridge` folder into your Arduino sketch directory.
4. Open `ThermoBridge.ino` from that folder. The sketch folder and `.ino` file have matching names.
5. Select your ESP32 board (for example, **ESP32 Dev Module**), the correct COM port, and upload.
6. Open Serial Monitor at **115200 baud**.

No external LCD library is required; the LCD driver uses the ESP32 Arduino `Wire` library.

## 5. Configuration

All project constants are in `Config.h`:

| Parameter | Default | Meaning |
|---|---:|---|
| `ADC_PIN` | 34 | ESP32 ADC input from the RC filter |
| `LCD_I2C_ADDRESS` | `0x27` | I2C address of the LCD backpack |
| `LCD_SDA_PIN` | 21 | ESP32 I2C SDA pin |
| `LCD_SCL_PIN` | 22 | ESP32 I2C SCL pin |
| `BRIDGE_VCC` | 5.0 V | Wheatstone bridge supply voltage |
| `BRIDGE_R1_OHMS` | 10000 Ohm | Upper-left fixed bridge resistor |
| `AMPLIFIER_VREF` | 1.6 V | Measured amplifier reference voltage |
| `AMPLIFIER_GAIN` | 3.0 | Total instrumentation-amplifier gain |
| `NTC_R0_OHMS` | 10000 Ohm | NTC nominal resistance at 25 C |
| `NTC_BETA_K` | 3950 K | Assumed Beta coefficient |

Change these values to match measured circuit values. In particular, measure the actual bridge supply and reference voltage rather than assuming they are exactly 5.0V and 1.6V.

## 6. Measurement equations

The current amplifier polarity is:

`Vamp = Vref + Gain * (Vright - Vleft)`

For the right bridge arm with equal 10 kOhm resistors:

`Vright = VCC / 2`

Recover the left bridge midpoint:

`Vleft = Vright - (Vamp - Vref) / Gain`

For the lower-left NTC and upper-left fixed resistor R1:

`R_NTC = R1 * Vleft / (VCC - Vleft)`

The Beta equation converts resistance to temperature:

`1/T = 1/T0 + (1/B) * ln(R_NTC/R0)`

where temperatures in this equation are in Kelvin. The displayed result is converted to degrees Celsius.

## 7. LCD output

The 16x2 LCD displays:

- First row: calculated temperature in degrees Celsius.
- Second row: calculated NTC resistance in kOhm.

The Serial Monitor continues to output comma-separated values in the same format used by the earlier project:

```text
Amplifier_V:0.595,NTC_kOhm:13.095,Temperature_C:19.05
```

If the LCD is not detected, temperature measurement continues and the values remain available through Serial Monitor.

## 8. Important calibration note

The thermistor's exact manufacturer and Beta coefficient are not yet known. `3950 K` is currently an assumption, not a verified datasheet value. Your current reading near room temperature is encouraging, but one room-temperature comparison does not establish the exact Beta coefficient or measurement accuracy. Use the thermistor datasheet or calibrate against a reliable reference thermometer at two or more temperatures for better accuracy.

The ESP32 `analogReadMilliVolts()` function is used rather than a simple `ADC * 3.3 / 4095` conversion. ADC readings can still have device-specific error, so calibration against a reliable voltmeter is useful.
