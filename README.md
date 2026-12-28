# EchoMetric – Programmable Ultrasonic Distance Intelligence

EchoMetric is a multifunctional Arduino Uno project that measures distance without touching an object. An HC-SR04 ultrasonic sensor sends sound waves, times the returning echo and shows the result on a 16x2 I2C LCD.

## Features

- **Distance Meter:** Live distance reading with a bar graph
- **Target Game:** Move an object to the given distance within 20 seconds; a hit within ±3 cm scores a point
- **Distance Alarm:** Set a distance from 5 to 400 cm; the beeper sounds and a light blinks when an object reaches it
- **Controls:** ON/OFF, Pause and Mode buttons, plus knobs for distance and beeper volume

## Components

- Arduino Uno
- HC-SR04 ultrasonic sensor
- 16x2 LCD with I2C module
- 3 push buttons
- 2 potentiometers (10 kΩ and 1 kΩ)
- Beeper and light
- Breadboard, jumper wires and USB cable

## Main Connections

| Part | Arduino Pin |
|---|---|
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| LCD SDA / SCL | A4 / A5 |
| ON/OFF, Pause, Mode buttons | D2, D3, D4 |
| Beeper | D8 |
| Distance knob | A1 |

## How It Works

Distance (cm) = echo time (µs) × 0.034 / 2

The time is divided by 2 because the sound travels to the object and back.

## Applications

Car parking assistance, water tank monitoring, smart dustbins, obstacle-avoiding robots and aids for visually impaired people.

## Future Scope

A bigger display, saved high scores and a wireless display.

## Author

**Manish Pradip Wani**
First-Year Computer Science Student
