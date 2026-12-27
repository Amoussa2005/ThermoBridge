# ThermoBridge

An ESP32 thermometer built around an NTC thermistor, a Wheatstone bridge and an LM324 instrumentation amplifier. Temperature and thermistor resistance are shown on a 16x2 I2C LCD and sent to the Serial Monitor.

![ThermoBridge on a breadboard](Images/Circuit.jpeg)

## Features

- Analog front end: Wheatstone bridge, 3-op-amp instrumentation amplifier (gain 3) and buffered 1.6 V reference, all on one LM324
- RC low-pass filter (10 kΩ, 10 µF, cutoff about 1.6 Hz)
- 64-sample ADC averaging with `analogReadMilliVolts()`
- Temperature calculated with the Beta equation, updated every 500 ms
- Built-in LCD driver, so no external LCD library is needed

## How it works

```text
NTC + bridge → instrumentation amplifier → RC filter → ESP32 ADC → LCD / Serial
```

![Schematic](Images/Schematic.png)

The amplifier output is:

```text
Vamp = Vref + G × (Vright − Vleft)
```

The firmware solves this for the thermistor side of the bridge, then converts resistance to temperature:

```text
Vright = VCC / 2
Vleft  = Vright − (Vamp − Vref) / G
R_NTC  = R1 × Vleft / (VCC − Vleft)
1/T    = 1/T0 + (1/B) × ln(R_NTC / R0)      (T in kelvin)
```

## Hardware

- ESP32 development board
- LM324 quad op-amp
- 10 kΩ NTC thermistor
- 16x2 LCD with PCF8574 I2C backpack
- Resistors: 10 kΩ, 5 kΩ, 2 kΩ, 330 Ω (see schematic)
- 10 µF capacitor
- Breadboard and jumper wires

## Wiring

| Signal | ESP32 pin |
|---|---|
| RC filter output | GPIO 34 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |
| Ground (common to all circuits) | GND |

The bridge and amplifier run from 5 V.

> **Warning:** ESP32 pins are not 5 V tolerant. Many LCD backpacks powered from 5 V pull SDA and SCL up to 5 V, so use a logic level shifter on those two lines.

## Getting started

1. Install the Arduino IDE and the ESP32 board package.
2. Open `ThermoBridge/ThermoBridge.ino`.
3. Select your board (for example, **ESP32 Dev Module**) and port, then upload.
4. Open the Serial Monitor at **115200 baud**.

Example serial output:

```text
Amplifier_V:0.595,NTC_kOhm:13.095,Temperature_C:19.05
```

## Configuration

Settings are in `ThermoBridge/Config.h`.

| Parameter | Default | Meaning |
|---|---|---|
| `LCD_I2C_ADDRESS` | `0x27` | Try `0x3F` if the LCD is not detected |
| `BRIDGE_VCC` | 5.0 V | Bridge supply voltage |
| `BRIDGE_R1_OHMS` | 10000 | Fixed resistor above the thermistor |
| `AMPLIFIER_VREF` | 1.6 V | Amplifier reference voltage |
| `AMPLIFIER_GAIN` | 3.0 | Amplifier gain |
| `NTC_R0_OHMS` | 10000 | Thermistor resistance at 25 °C |
| `NTC_BETA_K` | 3950 | Thermistor Beta coefficient (assumed) |

For better accuracy, set these to your measured values.

## Limitations

- With the default values, the useful range is roughly **16 °C to 35 °C**. Below this, the amplifier output is too low for accurate readings.
- Above about 36 °C, the amplifier output can exceed 3.3 V. Do not heat the sensor beyond this without adding protection on GPIO 34 or reducing the output swing.
- The Beta value of 3950 K is assumed, and the system has not been calibrated against a reference thermometer.

## Repository structure

```text
├── ThermoBridge/     Arduino source code
├── Proteus/          Simulation of the analog circuit
├── Images/           Circuit photo and schematic
└── README.md
```

## Author

Ali Moussa, Electrical Engineering student at the Lebanese University
