# Wiring Guide

## LEDs
- GPIO 2 -> 220–330 ohm resistor -> LED anode (+)
- LED cathode (-) -> GND
- GPIO 4 -> 220–330 ohm resistor -> second LED anode (+)
- Second LED cathode (-) -> GND

## HC-SR04
- VCC -> 5V/VIN (verify your board's power pin)
- GND -> GND
- TRIG -> GPIO 5
- ECHO -> GPIO 18 through a voltage divider

Use a common ground between the ESP32-S3 and sensor.

**Voltage divider example:** connect HC-SR04 ECHO to GPIO 18 through a divider using 1 kΩ from ECHO to GPIO 18 and 2 kΩ from GPIO 18 to GND. This reduces a nominal 5V echo signal to about 3.3V. Check actual resistor values and wiring before powering the circuit.
