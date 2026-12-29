#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R0, U8X8_PIN_NONE, 5, 4
);

const unsigned long interval = 500;
unsigned long lastUpdate = 0;

int step = 0;

void displayData(float voltage, float current, float power) {
  u8g2.clearBuffer();

  // Header
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(0, 9, "SMARTBENCH V1");
  u8g2.drawHLine(0, 12, 128);

  // Electrical parameters
  u8g2.setFont(u8g2_font_7x13_tr);

  u8g2.setCursor(0, 27);
  u8g2.print("V:");
  u8g2.setCursor(42, 27);
  u8g2.print(voltage, 2);
  u8g2.print(" V");

  u8g2.setCursor(0, 44);
  u8g2.print("I:");
  u8g2.setCursor(42, 44);
  u8g2.print(current, 1);
  u8g2.print(" mA");

  u8g2.setCursor(0, 61);
  u8g2.print("P:");
  u8g2.setCursor(42, 61);
  u8g2.print(power, 1);
  u8g2.print(" mW");

  u8g2.sendBuffer();
}

void setup() {
  u8g2.begin();
}

void loop() {
  unsigned long now = millis();

  if (now - lastUpdate >= interval) {
    lastUpdate = now;

    // Simulated electrical data
    float voltage = 5.0;
    float current = step * 10.0;
    float power = voltage * current;

    displayData(voltage, current, power);

    step = (step + 1) % 11;
  }
}
