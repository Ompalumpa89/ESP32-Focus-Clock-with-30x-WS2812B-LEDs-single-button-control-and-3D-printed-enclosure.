# ESP32 Focus Clock with WS2812B

A simple focus/Pomodoro clock using an ESP32 DevKit and 30 WS2812B LEDs.

## Functions

- 25 minute focus timer
- 5 minute break timer
- 30 LED progress display
- One-button control
- Pause/resume
- Long press reset
- 3D printed enclosure

## Hardware

- ESP32 DevKit / ESP32-WROOM-32
- 30 x WS2812B LED strip
- 1 x push button
- USB power supply
- 3D printed enclosure

## Wiring

| ESP32 | Component |
|------|-----------|
| VIN / 5V | WS2812B +5V |
| GND | WS2812B GND |
| GPIO 5 | WS2812B DIN |
| GPIO 18 | Button |
| GND | Button |

## Arduino IDE

Board:

```text
ESP32 Dev Module
```

Required library:

```text
Adafruit NeoPixel
```

## Button control

- Short press: start / pause / resume
- Long press: reset

## LED modes

- Warm orange: focus mode
- Blue: break mode
- Yellow blink: paused
- Green blink: finished

## 3D print

The STL folder contains the square enclosure used for the prototype:

- bottom/base with integrated middle ring
- diffuser lid
- combined print file for 180 x 180 mm bed

Recommended print settings:

- PLA or PETG
- 0.20 mm layer height
- 15-25% infill
- no support normally required
- use white or translucent filament for the diffuser lid
