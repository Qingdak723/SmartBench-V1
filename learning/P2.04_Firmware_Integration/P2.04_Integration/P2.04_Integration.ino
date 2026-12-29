#include <Wire.h>

//INA219 libraries
#include "DFRobot_INA219.h"

//OLED libraries
#include <U8g2lib.h>

const int SDA_PIN = 4;
const int SCL_PIN = 5;
const unsigned long interval = 500;
unsigned long lastUpdate;
const int BAUD_RATE = 115200;
unsigned long startTime;
bool firstSample = true;

//INA219 setup
DFRobot_INA219_IIC ina219(&Wire, INA219_I2C_ADDRESS4);

//OLED setup + pinout
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN
);

//OLED display function
void displayData(float voltage, float current, float power){
  u8g2.clearBuffer();

  //Header
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(0, 9, "SmartBench V1");
  u8g2.drawHLine(0, 12, 128);

  //Data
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

void readCalibration(){
  Wire.beginTransmission(0x45);
  Wire.write(0x05);

  if(Wire.endTransmission(false) == 0 && Wire.requestFrom(0x45, 2) == 2){
    uint16_t calibration = Wire.read() << 8;
    calibration |= Wire.read();
    // Serial.print("Calibration Register: ");
    // Serial.println(calibration);
  }
  // else{
  //   Serial.println("Register read failed");
  // }
}

void logData(float time, float voltage, float current, float power){
  time /= 1000;
  current /= 1000;
  power /= 1000;
  Serial.print(time, 3);
  Serial.print(",");
  Serial.print(voltage, 3);
  Serial.print(",");
  Serial.print(current, 3);
  Serial.print(",");
  Serial.print(power, 6);
  Serial.println();
}

void setup() {
  Serial.begin(BAUD_RATE);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
  
  //OLED setup
  u8g2.begin();

  //INA219 initialization
  while(ina219.begin() != true){
    // Serial.println("INA219 initialization failed");
    delay(1000);
  }
  // Serial.println("INA219 initialized successfully");
  // Serial.println();

  lastUpdate = millis();

  Serial.println("time_s,voltage_V,current_A,power_W");
}

void loop() {
  unsigned long now = millis();
  if(now - lastUpdate >= interval){
    if(firstSample == true){
      startTime = now;
      firstSample = false;
    }
    lastUpdate = now;

    float voltage = ina219.getBusVoltage_V();
    float current = ina219.getCurrent_mA();
    float power = voltage * current;

    displayData(voltage, current, power);
    readCalibration();
    
    float time = now - startTime;
    logData(time, voltage, current, power);
  }
}
