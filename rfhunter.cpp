#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

/*

RFHunter V4.02 (community maintenance revision)

Code is property of Matthew Rogers, 2024 matthewrogers.org
This code is free to use under the GNU GPLv3 license.

https://x.com/rogerscissp

2024-10-19 V4.01 - Added a display recovery mechanism in case the display is not found on startup.

*/

/*
I'm including the parts I used in the BOM. I've included links to Amazon, but these are not affiliate links. You can buy these anywhere.

The attached 3mf file is the case I designed in Fusion 360. You'll want to use supports to print it, but it's aligned on the bed properly in two separate plates. All of these parts clip in perfectly.

Parts
1. ESP-WROOM-32 - https://www.amazon.com/gp/product/B08D5ZD528
2. AD8317 - https://www.amazon.com/gp/product/B07FHZXTCZ
3. 10k Potentiometer - https://www.amazon.com/gp/product/B0CSW6D1N4
5. 3000mah Battery - https://www.amazon.com/gp/product/B08T6GT7DV
6. Charge Controller - https://www.amazon.com/gp/product/B08DNK398S
7. Boost Converter - https://www.amazon.com/gp/product/B09S8ZDVBN
8. 128x64 OLED Display - https://www.amazon.com/gp/product/B0D2RLXLBZ
9. Piezo Buzzer - https://www.amazon.com/Cylewet-Terminals-Electronic-Electromagnetic-Impedance/dp/B01NCOXB2Q
10. Power Switch - https://www.amazon.com/gp/product/B007QAJUUS

Consumables and Tools
1. Dupont Wires - https://www.amazon.com/gp/product/B01EV70C78
2. Solder and Soldering Iron - https://www.amazon.com/gp/product/B0CZ94B328
3. Wire Stripper - https://www.amazon.com/gp/product/B0B4J8C8FD
*/

// See README.md for hardware safety and wiring limitations.

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Pin definitions for ESP32
#define RF_SENSOR_PIN 34   // ADC1_CH6 (GPIO 34)
#define POT_PIN 35         // ADC1_CH7 (GPIO 35)
#define OLED_SDA 21        // Default SDA pin for ESP32
#define OLED_SCL 22        // Default SCL pin for ESP32
#define BUZZER_PIN 5       // You can choose any digital pin

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int numReadings = 20;
int readings[numReadings];
int readIndex = 0;
long total = 0;

int baselineRaw = 0;
bool displayInitialized = false;

int getBaselineRange() {
  int potValue = analogRead(POT_PIN);
  // Map potentiometer value to 0-200 range
  return map(potValue, 0, 4095, 0, 200);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println(F("\n\nRF Signal Scanner - ESP32 with AD8317"));

  // Initialize I2C communication for the display
  Wire.begin(OLED_SDA, OLED_SCL);

  // Try to initialize the display multiple times if needed
  for (int attempt = 0; attempt < 3 && !displayInitialized; attempt++) {
    Wire.beginTransmission(0x3C);
    if (Wire.endTransmission() == 0 &&
        display.begin(SSD1306_SWITCHCAPVCC, 0x3C, true, false)) {
      displayInitialized = true;
    } else {
      Serial.println(F("SSD1306 initialization failed, retrying..."));
      // Perform a soft reset by reinitializing I2C
      Wire.end();
      delay(100);
      Wire.begin(OLED_SDA, OLED_SCL);
      delay(100);
    }
  }

  if (!displayInitialized) {
    Serial.println(F("SSD1306 initialization failed after multiple attempts"));
    // Continue without OLED access.
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // Display initialization success message
    display.setCursor(0, 0);
    display.println(F("Display initialized"));
    display.display();
    delay(1000);
  }

  pinMode(RF_SENSOR_PIN, INPUT);
  pinMode(POT_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Establish baseline
  long sum = 0;
  for (int i = 0; i < 100; i++) {
    sum += analogRead(RF_SENSOR_PIN);
    delay(10);
  }
  baselineRaw = sum / 100;

  Serial.print(F("Baseline Raw: "));
  Serial.println(baselineRaw);

  if (displayInitialized) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("RF Signal Scanner"));
    display.setCursor(0, 16);
    display.print(F("Baseline: "));
    display.println(baselineRaw);
    display.display();
    delay(2000);
  }

  for (int i = 0; i < numReadings; i++) {
    readings[i] = baselineRaw;
  }
  total = baselineRaw * numReadings;

  Serial.println(F("Setup complete"));
}


void loop() {
  int baselineRange = getBaselineRange();

  total = total - readings[readIndex];
  readings[readIndex] = analogRead(RF_SENSOR_PIN);
  total = total + readings[readIndex];
  readIndex = (readIndex + 1) % numReadings;

  int average = total / numReadings;

  int signalStrength = 0;
  if (baselineRange > 0) {
    signalStrength = map(average, baselineRaw, baselineRaw - baselineRange, 0, 10);
    signalStrength = constrain(signalStrength, 0, 10);
  }

  Serial.print(F("Raw: "));
  Serial.print(average);
  Serial.print(F(" Range: "));
  Serial.print(baselineRange);
  Serial.print(F(" Strength: "));
  Serial.println(signalStrength);

  if (displayInitialized) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("Relative RF level"));
    display.setCursor(0, 12);
    display.print(F("Raw: "));
    display.print(average);
    display.setCursor(0, 22);
    display.print(F("Range: "));
    display.print(baselineRange);
    display.setCursor(0, 32);
    display.print(F("Strength: "));
    display.print(signalStrength);

    constexpr int barCount = 10;
    constexpr int barWidth = 11;
    constexpr int barSpacing = 2;
    constexpr int graphWidth = barCount * barWidth + (barCount - 1) * barSpacing;
    constexpr int startX = (SCREEN_WIDTH - graphWidth) / 2;
    static_assert(graphWidth <= SCREEN_WIDTH, "Bars must fit on OLED");
    constexpr int barMaxHeight = 20;
    for (int i = 0; i < barCount; ++i) {
      int barHeight = (i < signalStrength) ? map(i, 0, 9, 5, barMaxHeight) : 2;
      display.fillRect(startX + i * (barWidth + barSpacing),
                       SCREEN_HEIGHT - barHeight, barWidth, barHeight, SSD1306_WHITE);
    }
    display.display();
  }

  // Beep based on signal strength
  if (signalStrength > 0) {
    int freq = map(signalStrength, 1, 10, 500, 2000);
    tone(BUZZER_PIN, freq, 50);
  }

  delay(100);
}
