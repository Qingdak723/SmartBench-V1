const int BAUD_RATE = 115200;
const unsigned long SERIAL_INTERVAL = 1000;

void setup() {
  Serial.begin(BAUD_RATE);
}

void loop() {
  float voltage = 5.2;
  float current = 0.35;
  float power = calculatePower(voltage, current);

  Serial.printf("Voltage: %.2f V, Current: %.2f A, Power: %.2f W\n", voltage, current, power);
  delay(SERIAL_INTERVAL);
}

float calculatePower(float voltage, float current) {
  return voltage * current;
}