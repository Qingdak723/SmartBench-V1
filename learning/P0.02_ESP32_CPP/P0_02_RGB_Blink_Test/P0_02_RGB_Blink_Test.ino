const int LED_PIN = 8;
const int RGB_INTENSITY = 20;
const unsigned long BLINK_INTERVAL = 1000;

void setup() {
  rgbLedWrite(LED_PIN, 0, 0, 0);
}

void loop() {
  // Red
  rgbLedWrite(LED_PIN, RGB_INTENSITY, 0, 0);
  delay(BLINK_INTERVAL);

  // Green
  rgbLedWrite(LED_PIN, 0, RGB_INTENSITY, 0);
  delay(BLINK_INTERVAL);

  // Blue
  rgbLedWrite(LED_PIN, 0, 0, RGB_INTENSITY);
  delay(BLINK_INTERVAL);

  // Off
  rgbLedWrite(LED_PIN, 0, 0, 0);
  delay(BLINK_INTERVAL);
}