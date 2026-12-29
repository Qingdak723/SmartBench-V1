#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R0, U8X8_PIN_NONE, 5, 4
);

unsigned long lastUpdate = 0;
const unsigned long interval = 500;

int step = 0;

void setup() {
  u8g2.begin();
}

void loop() {
  unsigned long now = millis();

  if (now - lastUpdate >= interval) {
    lastUpdate = now;

    float current = step * 0.1;

    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.drawStr(0, 10, "Current");

    u8g2.setFont(u8g2_font_ncenB14_tr);
    u8g2.setCursor(0, 32);
    u8g2.print(current, 2);
    u8g2.print(" A");

    u8g2.drawFrame(4, 42, 120, 14);
    u8g2.drawBox(6, 44, step * 116 / 10, 10);

    u8g2.sendBuffer();

    step = (step + 1) % 11;
  }
}
