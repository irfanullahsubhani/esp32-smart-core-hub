# ESP32 Smart Core Hub

A local-network IoT dashboard built with an ESP32-S3. The dashboard lets a user switch two LEDs from a web browser and monitor distance from an HC-SR04 ultrasonic sensor.

## Features

- Wi-Fi connection using your local router/hotspot
- Browser dashboard with a dark interface
- LED 1 control on GPIO 2
- LED 2 control on GPIO 4
- HC-SR04 distance reading (TRIG GPIO 5, ECHO GPIO 18)
- Live status refresh every second

## Hardware

- ESP32-S3 development board
- HC-SR04 ultrasonic sensor
- 2 LEDs
- 2 current-limiting resistors (typically 220–330 ohms)
- Breadboard and jumper wires
- Voltage divider for the HC-SR04 ECHO signal

## Wiring

| Component | ESP32-S3 |
|---|---:|
| LED 1 anode (through resistor) | GPIO 2 |
| LED 1 cathode | GND |
| LED 2 anode (through resistor) | GPIO 4 |
| LED 2 cathode | GND |
| HC-SR04 VCC | 5V / VIN (check board) |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | GPIO 5 |
| HC-SR04 ECHO | GPIO 18 through a voltage divider |

**Important:** ESP32 GPIO pins are 3.3V logic and are not 5V tolerant. Do not connect the HC-SR04 ECHO pin directly to GPIO 18. Use a resistor voltage divider to reduce the signal to approximately 3.3V.

## Software setup

1. Install the Arduino IDE.
2. Install Espressif's **esp32** board package using Boards Manager.
3. Select the correct ESP32-S3 board and COM port.
4. Open `esp32-smart-core-hub.ino`.
5. Replace the Wi-Fi placeholders:

   ```cpp
   const char* WIFI_SSID = "YOUR_WIFI_NAME";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   ```

6. Upload the sketch.
7. Open Serial Monitor at **115200 baud**.
8. After Wi-Fi connects, copy the printed dashboard URL (for example, `http://192.168.1.10`) into a browser on the same Wi-Fi network.

## Project structure

```text
esp32-smart-core-hub/
├── esp32-smart-core-hub.ino
├── README.md
└── .gitignore
```

## Troubleshooting

- **No IP address:** Check the Wi-Fi name/password and ensure the network is 2.4 GHz if your board/router requires it.
- **Dashboard does not open:** Make sure the phone/laptop and ESP32 are on the same local network.
- **Distance says No echo:** Check TRIG/ECHO wiring, common GND, sensor power, and the ECHO voltage divider.
- **LED does not switch:** Confirm LED polarity, resistor connection, and that the selected board exposes the configured GPIO pins.

## Security note

This is a local-network learning project, not an internet-facing secure system. Do not expose the web server directly to the public internet. Do not commit real Wi-Fi passwords, API keys, or other secrets.

## Future improvements

- Add password-protected dashboard access
- Add distance threshold alerts
- Add mobile-friendly charts and sensor history
- Add MQTT integration
- 
## Featured Projects

### ESP32 Smart Core Hub
An ESP32-S3 based IoT project featuring:
- Wi-Fi based web dashboard
- Two LED controls
- Ultrasonic distance monitoring
- Responsive dark-themed interface

[View Project](https://github.com/irfanullahsubhani/esp32-smart-core-hub)


