# IoT Weather Station + Multi-Board Dashboard

My first electronics/embedded systems project, built from a mixed box of leftover Arduino and Raspberry Pi parts during the summer before starting the 3-2 Engineering program at WashU. No prior EE/CS coursework going in — this was learned from scratch, mistakes included.

## What it does

A NodeMCU (ESP8266) reads live temperature and ambient light data and serves it two ways at once:

1. As a webpage, viewable from any device on the same WiFi network.
2. Over a serial link to a dedicated Arduino Uno, which drives a 16x2 LCD showing the same readings locally, with no network required.

A Raspberry Pi 4 with a 7" touchscreen acts as a always-on dashboard, displaying the NodeMCU's webpage.

## Architecture

Three boards, each with one job:

- **NodeMCU (ESP8266)** — reads sensors, connects to WiFi, hosts the webpage, and streams readings out over its TX pin as plain text (`DATA,<tempC>,<lux>`).
- **Arduino Uno** — dedicated to driving the LCD. Listens for that serial data feed and displays it. Chosen for this job specifically because the ESP8266 ran out of safe GPIO pins once sensors, WiFi, and a 6-wire parallel LCD were all accounted for (see "Lessons learned" below).
- **Raspberry Pi 4 + 7" touchscreen** — runs a browser pointed at the NodeMCU's webpage as a standalone dashboard display.

```
[BH1750 light sensor]  --I2C-->  [NodeMCU] --TX--> [Arduino Uno] --> [16x2 LCD]
[DS18B20 temp sensor]  --OneWire-->  |
                                     v
                              [WiFi webpage] <-- [Raspberry Pi touchscreen, via browser]
```

## Hardware used

- NodeMCU ESP8266 (HiLetGo)
- Arduino Uno
- Adafruit BH1750 light sensor (I2C)
- DS18B20 waterproof temperature sensor (OneWire, with 4.7k–10k pull-up resistor)
- 16x2 parallel LCD (HD44780/LCM1602C) + trimmer potentiometer for contrast
- Raspberry Pi 4 Model B + official 7" DSI touchscreen
- Breadboards, jumper wires

## Code

- [`nodemcu/weather_station.ino`](./nodemcu/weather_station.ino) — sensor reading, WiFi, web server, serial data feed
- [`uno/lcd_display.ino`](./uno/lcd_display.ino) — receives serial data, drives the LCD

Before uploading `weather_station.ino`, replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your own network credentials — these are deliberately left as placeholders and not committed.

## Lessons learned (the part that actually took the time)

- **ESP8266 boot-strapping pins.** D3, D4, and D8 on the NodeMCU (GPIO0, GPIO2, GPIO15) determine how the chip boots and enters programming mode. Wiring anything to them causes upload failures or unreliable boots — found this the hard way after wiring an LCD directly to the NodeMCU and losing the ability to re-upload code.
- **Pin budget on the ESP8266.** Between I2C (2 pins), OneWire (1 pin), and hardware serial (2 pins, needed for USB programming), only 6 of the NodeMCU's 11 exposed pins are actually safe to use — not enough for a 6-wire parallel LCD on top of the sensors. Solved by offloading the LCD to a second microcontroller (the Uno) that talks to the NodeMCU over a single serial wire.
- **Breadboard power rails aren't always continuous.** Several "should be working" wiring failures traced back to a hidden gap in the middle of a full-size breadboard's power rail — the two halves looked like one continuous strip but weren't electrically joined.
- **Motor/fan startup current can brown out a shared power rail.** Driving a fan through an L293D off the same 5V pin powering the LCD caused the Uno's onboard regulator to overheat and brown out, killing the display. Motor/actuator power needs to be supplied separately from logic/display power, sharing only a common ground reference.
- **I2C vs. OneWire vs. parallel:** three different sensor/display protocols, three different wiring philosophies (2-wire addressed bus with built-in pull-ups, 1-wire self-timed protocol needing an external pull-up, and a 6-wire direct parallel interface needing its own contrast biasing).

## Status

Working: WiFi sensor readings, local LCD display, Raspberry Pi dashboard view.

Paused: temperature-triggered fan control (isolated to a specific hardware fault — either the L293D driver chip or a wiring fault — still needs a multimeter to fully diagnose; motor power now correctly isolated from the display's power rail in the meantime).

Not yet attempted: humidity-triggered mist module (missing the physical atomizer part), stepper-motor-driven vent flap with limit-switch homing.
