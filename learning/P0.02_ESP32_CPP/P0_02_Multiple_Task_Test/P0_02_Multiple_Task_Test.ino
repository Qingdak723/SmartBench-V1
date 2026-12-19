const int LED_PIN = 4;
const int BAUD_RATE = 115200;

const unsigned long SAMPLE_INTERVAL = 100;
const unsigned long SERIAL_INTERVAL = 1000;
const unsigned long DISPLAY_INTERVAL = 500;
const unsigned long LED_INTERVAL = 250;

void setup() {
  Serial.begin(BAUD_RATE);
  Serial.println("System Started");
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}
void loop() {
  static int sampleStep = 0;

  static float voltage = 5.0;
  static float current = 0.0;
  static float power = 0.0;

  unsigned long currentTime = millis();

  static unsigned long samplePreviousTime = 0;
  static unsigned long serialPreviousTime = 0;
  static unsigned long displayPreviousTime = 0;
  static unsigned long ledPreviousTime = 0;
  static bool ledState = false;

  if(currentTime - samplePreviousTime >= SAMPLE_INTERVAL){
    sampleStep++;
    if(sampleStep > 10){
      sampleStep = 0;
    }
    current = sampleStep / 10.0f;

    power = calculatePower(voltage, current);

    unsigned long elapsedTime = currentTime - samplePreviousTime;
    unsigned long remainder = elapsedTime % SAMPLE_INTERVAL;
    samplePreviousTime = currentTime - remainder;
  }

  if(currentTime - serialPreviousTime >= SERIAL_INTERVAL){
    printData(voltage, current, power);
    serialPreviousTime = currentTime;
  }

  if(currentTime - displayPreviousTime >= DISPLAY_INTERVAL){
    updateDisplay(power);
    displayPreviousTime = currentTime;
  }

  if(currentTime - ledPreviousTime >= LED_INTERVAL){
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
    ledPreviousTime = currentTime;
  }
}

float calculatePower(float voltage, float current){
  return voltage * current;
}

void printData(float voltage, float current, float power){
  Serial.printf("[SERIAL] V: %.2f V | I: %.2f A | P: %.2f W\n", voltage, current, power);
}

void updateDisplay(float power){
  Serial.printf("[OLED] Power: %.2f W\n", power);
}