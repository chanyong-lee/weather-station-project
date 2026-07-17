// Arduino Uno — dedicated LCD driver. Receives sensor readings from the
// NodeMCU over a single serial wire (NodeMCU TX -> Uno pin 10) and
// displays them on a 16x2 parallel LCD.
//
// Moved to a second board because the ESP8266 doesn't have enough safe
// GPIO pins left for a 6-wire parallel LCD once WiFi, I2C, and OneWire
// are already using some. See the project README for details.

#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2); // RS, E, D4, D5, D6, D7
SoftwareSerial nodemcuSerial(10, 9);   // RX, TX (TX unused, one-way link)

void setup() {
  lcd.begin(16, 2);
  nodemcuSerial.begin(9600);
  lcd.print("Waiting for");
  lcd.setCursor(0, 1);
  lcd.print("data...");
}

void loop() {
  if (nodemcuSerial.available()) {
    String line = nodemcuSerial.readStringUntil('\n');
    if (line.startsWith("DATA,")) {
      line.remove(0, 5);
      int commaIndex = line.indexOf(',');
      String tempStr = line.substring(0, commaIndex);
      String luxStr = line.substring(commaIndex + 1);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(tempStr);
      lcd.print("C");

      lcd.setCursor(0, 1);
      lcd.print("Light: ");
      lcd.print(luxStr);
      lcd.print("lx");
    }
  }
}
