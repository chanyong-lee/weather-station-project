// NodeMCU (ESP8266) — reads BH1750 light sensor + DS18B20 temp sensor,
// hosts a webpage with live readings, and streams the same readings
// out over TX as plain text for a second board (Arduino Uno) to display.

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <BH1750.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

BH1750 lightMeter;

#define ONE_WIRE_BUS D5
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Found via a OneWire address scan — replace with your own sensor's address.
DeviceAddress tempSensor = {0x28, 0x36, 0x61, 0x96, 0xF0, 0x01, 0x3C, 0x74};

ESP8266WebServer server(80);

void handleRoot() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempC(tempSensor);
  float lux = lightMeter.readLightLevel();

  String html = "<html><body>";
  html += "<h1>Weather Station</h1>";
  html += "<p>Temperature: " + String(tempC) + " C</p>";
  html += "<p>Light: " + String(lux) + " lx</p>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  lightMeter.begin();
  sensors.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 1000) {
    lastUpdate = millis();
    sensors.requestTemperatures();
    float tempC = sensors.getTempC(tempSensor);
    float lux = lightMeter.readLightLevel();

    // Sent to the Arduino Uno over TX, which drives the LCD.
    Serial.print("DATA,");
    Serial.print(tempC);
    Serial.print(",");
    Serial.println(lux);
  }
}
