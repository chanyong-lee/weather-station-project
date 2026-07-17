# Build Guide

Full rebuild instructions, from bare parts to working dashboard.

## 1. Software setup

1. Install the Arduino IDE (arduino.cc/en/software).
2. Add ESP8266 board support: Arduino IDE menu → Settings → paste this into "Additional boards manager URLs":
   `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
3. Tools → Board → Boards Manager → search "esp8266" → install "esp8266 by ESP8266 Community."
4. Tools → Manage Libraries → install: **BH1750** (Christopher Laws), **OneWire**, **DallasTemperature**.

## 2. NodeMCU wiring

### BH1750 light sensor (I2C)

| BH1750 pin | NodeMCU pin |
|---|---|
| VIN | 3V3 |
| GND | GND |
| SCL | D1 |
| SDA | D2 |

No pull-up resistors needed — built onto the Adafruit STEMMA QT breakout.

### DS18B20 temperature sensor (OneWire)

| DS18B20 wire | NodeMCU pin |
|---|---|
| VCC (red) | 3V3 |
| GND (black) | GND |
| DATA (yellow) | D5 |

Also required: a 4.7k–10k pull-up resistor bridging the DATA line to VCC (same row as the yellow wire on one leg, same row as the red wire on the other leg). Without it, the sensor returns -127°C.

Each physical sensor has a unique address. To find yours, upload a simple OneWire address scanner sketch, read the address from Serial Monitor, and paste it into the `DeviceAddress tempSensor = {...}` line in `nodemcu/weather_station.ino`.

**Avoid NodeMCU pins D3, D4, and D8** for anything — these are boot-mode strapping pins (GPIO0, GPIO2, GPIO15). Wiring external circuits to them causes upload failures and unreliable boots.

## 3. Arduino Uno wiring (LCD + serial link)

### 16x2 LCD (parallel, e.g. LCM1602C)

| LCD pin | Uno pin |
|---|---|
| GND | GND |
| VDD | 5V |
| VO | potentiometer middle pin (see below) |
| RS | pin 12 |
| RW | GND |
| E | pin 11 |
| DB4 | pin 5 |
| DB5 | pin 4 |
| DB6 | pin 3 |
| DB7 | pin 2 |
| BL1 | 5V |
| BL2 | GND |

DB0–DB3 are left disconnected (4-bit mode only needs DB4–DB7).

### Contrast potentiometer

- Middle pin (wiper) → LCD VO
- One outer pin → Uno 5V
- Other outer pin → Uno GND

### NodeMCU → Uno serial link

| NodeMCU pin | Uno pin |
|---|---|
| TX | pin 10 |
| GND | GND |

This is a one-way link: the NodeMCU streams `DATA,<tempC>,<lux>` once a second, and the Uno's SoftwareSerial listens on pin 10 and updates the LCD.

## 4. Raspberry Pi dashboard setup

1. Flash Raspberry Pi OS (64-bit, with desktop) onto a microSD card using Raspberry Pi Imager. In the advanced settings (gear icon / Ctrl+Shift+X), pre-configure hostname, WiFi SSID/password, and enable SSH — saves doing it on-device later.
2. Insert the microSD card into the Pi.
3. Connect the official 7" touchscreen: the DSI ribbon cable, **plus** two separate jumper wires for power (red to GPIO pin 2, black to GPIO pin 6). Both are required — the ribbon cable alone doesn't power the screen.
4. Power on with a 5V/3A-capable USB-C supply. Watch for a small lightning bolt icon on screen — that indicates the power supply is undersized.
5. Once booted, open the browser and navigate to the NodeMCU's IP address (see below) to view the live dashboard.

## 5. Uploading the code

- `nodemcu/weather_station.ino` → Board: "NodeMCU 1.0 (ESP-12E Module)". Replace `YOUR_WIFI_SSID` / `YOUR_WIFI_PASSWORD` with your real network credentials before uploading (keep your real credentials out of anything you commit to a public repo).
- `uno/lcd_display.ino` → Board: "Arduino Uno".

After the NodeMCU connects to WiFi, its IP address prints in Serial Monitor (9600 baud) — that's the address to use both from a browser on any device, and on the Raspberry Pi's dashboard browser.

## Known pitfalls (things that cost real time to debug)

- **Breadboard power rails can have a hidden gap** in the middle on full-size boards — the two halves look continuous but aren't electrically joined. If something that "should" be powered isn't, check for this before anything else.
- **Motor/fan power needs its own supply**, separate from whatever's powering a display or logic circuit on the same board. Pulling both from one board's 5V pin can brown out the regulator.
- **On a 16-pin DIP chip** (like the L293D motor driver), always confirm pin 1 via the notch/dot marking before wiring — it's easy to be off by one around the whole chip.
