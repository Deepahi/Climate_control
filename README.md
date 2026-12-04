# Temperature-Based Climate Control System

An Arduino-based temperature-controlled fan system that automatically adjusts motor speed according to the surrounding temperature. The project uses a **TMP36 temperature sensor**, an **Arduino Uno**, and PWM control to vary the fan/motor speed.

## Project Overview

The TMP36 sensor measures the ambient temperature and sends an analog voltage to the Arduino. The Arduino converts this voltage into a temperature value in degrees Celsius, then adjusts the motor speed based on the measured temperature.

- **Below 27°C:** Motor is OFF.
- **From 27°C to below 40°C:** Motor speed increases gradually as temperature rises.
- **At 40°C and above:** Motor runs at maximum speed.

The temperature and corresponding PWM value are printed to the Serial Monitor every 500 milliseconds.

## Components Used

- Arduino Uno
- TMP36 temperature sensor
- DC motor / fan
- Motor driver stage (as used in the circuit)
- Protection diode (as shown in the circuit)
- Connecting wires
- USB cable / suitable power supply

> Refer to the circuit screenshots in the project PDF for the simulated wiring arrangement.

## Working Principle

1. The TMP36 sensor provides an analog voltage proportional to temperature.
2. Arduino reads the sensor output through analog pin `A0`.
3. The analog reading (0–1023) is converted into voltage using the 5 V reference.
4. The TMP36 conversion formula is applied:

   `Temperature (°C) = (Voltage - 0.5) × 100`

5. The Arduino calculates a PWM value according to the temperature:
   - `0` below 27°C
   - A linearly increasing value from `0` to `255` between 27°C and 40°C
   - `255` at 40°C or above
6. `analogWrite()` sends the PWM signal through digital pin `9` to control the motor speed.

## Pin Connections

| Arduino pin | Connected component | Purpose |
|---|---|---|
| `A0` | TMP36 output | Reads temperature sensor voltage |
| `D9` | Motor driver control input | PWM motor-speed control |
| `5V` | Sensor supply | Powers the TMP36 |
| `GND` | Sensor / driver ground | Common ground |

**Important:** Do not connect a motor directly to an Arduino I/O pin. Use an appropriate transistor or motor-driver circuit, a suitable external motor supply when required, and a protection diode for an inductive DC motor. Ensure the Arduino and motor-driver grounds are common.

## Temperature-to-PWM Control

| Temperature | PWM value | Motor behavior |
|---|---:|---|
| Below 27°C | `0` | OFF |
| 27°C | `0` | Starts at minimum |
| Between 27°C and 40°C | `0–254` (increases with temperature) | Speed increases gradually |
| 40°C and above | `255` | Maximum speed |

The intermediate PWM value is calculated as:

`PWM = (Temperature - 27) × 255 / 13`

The result is converted to an integer before being sent to `analogWrite()`.

## Software and Simulation

- **Programming language:** Arduino C/C++
- **IDE:** Arduino IDE
- **Simulation reference:** Autodesk Tinkercad Circuits
- **Serial Monitor baud rate:** `9600`

## How to Run

1. Open `super_jaiks_kieran1.ino` in the Arduino IDE.
2. Connect the TMP36 output to `A0` and the motor-driver PWM input to `D9`, following the circuit diagram.
3. Select **Arduino Uno** as the board and choose the correct port.
4. Upload the sketch to the Arduino.
5. Open the Serial Monitor and set the baud rate to `9600`.
6. Change the simulated or sensed temperature and observe the temperature and PWM readings. The motor speed should respond to the temperature thresholds.

## Serial Monitor Output

The sketch prints readings in this format:

```text
Temp: 30.5C, PWM: 68
Temp: 35.0C, PWM: 156
Temp: 40.2C, PWM: 255
```

*The values above are illustrative; actual readings depend on the sensor and temperature.*

## Future Improvements

- Add an LCD or OLED display to show the measured temperature and fan status.
- Add user-adjustable temperature thresholds.
- Add temperature filtering to reduce fluctuations in motor speed.
- Enclose the circuit and use a suitably rated fan driver for a practical climate-control application.

## Repository Files

```text
.
├── super_jaiks_kieran1.ino
├── Deepa_1109102_climatecontrolproject.pdf
└── README.md
```

## Project Note

This is an educational prototype demonstrating temperature sensing and PWM-based motor-speed control. It is not a certified room climate-control or HVAC system.
