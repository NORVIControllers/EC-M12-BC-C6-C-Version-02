/*
   EC-M12-BC-C6-C-A
*/


#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <SPI.h>
#include "SD.h"
#include <STM32LowPower.h>

#define SCL_PIN PA9
#define SDA_PIN PA10

#define GSM_POWER PA1
#define GSM_TX PA2
#define GSM_RX PA3

#define MISO_PIN PA6
#define MOSI_PIN PA7
#define SCLK_PIN PA5

#define LED_PIN PB11

#define BOOST_EN PA4


// SD Paramerters
#define SD_chipSelect PB0
Sd2Card card;
SdVolume volume;
SdFile root;

bool testRun = false;

TwoWire Wire2(SDA_PIN, SCL_PIN);

HardwareSerial Serial2(GSM_RX, GSM_TX);


Adafruit_ADS1115 ads1;
const float V_Factor = 3.3 / 1.65;
const float mA_Factor = 4.096 / 3269.826;


unsigned long int timer1 = 0;

void setup() {
  Serial.begin(115200);

  Serial.println("EC-M12-BC-C6-C-D");
  delay(100);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BOOST_EN, OUTPUT);
  pinMode(GSM_POWER, OUTPUT);

  Serial2.begin(115200);
  delay(100);

  digitalWrite(BOOST_EN, HIGH);
  delay(100);

  SPI.begin();
  delay(100);

  LowPower.begin();

  digitalWrite(GSM_POWER, HIGH);   // Set GSM_RESET pin LOW to reset
  delay(200);                     // Hold reset for 200ms
  digitalWrite(GSM_POWER, LOW);  // Release reset
  delay(2000);

  Wire2.begin();

  if (!ads1.begin(0x49)) {
    Serial.println("Failed to initialize ADS 1 .");
    while (1);
  }
  ads1.setGain(GAIN_ONE);  // 1x gain +/- 4.096V  (1 bit = 0.125mV)

  I2C_SCAN();
  delay(1000);

  // RTC

  SD_CHECK();
  delay(1000);

  GSM_TEST();
  delay(1000);
}

void loop() {

  digitalWrite(LED_PIN, HIGH);
  delay(100);
  digitalWrite(LED_PIN, LOW);
  delay(100);

  float current0 = ads1.readADC_SingleEnded(0) * mA_Factor;
  float current1 = ads1.readADC_SingleEnded(1) * mA_Factor;
  float voltage2 = (ads1.readADC_SingleEnded(2) * 4.096 / 32767.0) * V_Factor;

  Serial.print("Current 0: "); Serial.print(current0); Serial.println(" mA");
  Serial.print("Current 1: "); Serial.print(current1); Serial.println(" mA");
  Serial.print("BATTERY VOLTAGE : "); Serial.print(voltage2); Serial.println(" V");

  if (Serial.available())
  {
    String command = Serial.readStringUntil('\n');
    command.trim();

    // ONLY LP enters low power
    if (command.equalsIgnoreCase("LP"))
    {
      LOW_POWER_MODE();
    }
    else
    {
      // ALL OTHER COMMANDS -> GSM
      Serial2.println(command);
    }
  }

  // GSM -> PC
  while (Serial2.available())
  {
    Serial.write(Serial2.read());
  }

  delay(600);

  Serial.println("-----------------------");
}



void SD_CHECK() {
  Serial.print("\nInitializing SD card...");
  if (!card.init(SPI_HALF_SPEED, SD_chipSelect))
  { Serial.println("CARD NOT FOUND");
  }
  else
  {
    Serial.println("SD WORKING");
  }

  Serial.print("\nCard type: ");
  Serial.println(card.type());
  if (!volume.init(card)) {
    Serial.println("Could not find FAT16/FAT32 partition.\nMake sure you've formatted the card");
    return;
  }
  if (!SD.begin(SD_chipSelect)) {
    Serial.println("Card failed, or not present");
    // don't do anything more:
    return;
  }

}

void I2C_SCAN() {
  byte error, address;
  int deviceCount = 0;

  Serial.println("Scanning...");

  for (address = 1; address < 127; address++) {
    Wire2.beginTransmission(address);
    error = Wire2.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println("  !");

      deviceCount++;
      delay(1);  // Wait for a moment to avoid overloading the I2C bus
    }
    else if (error == 4) {
      Serial.print("Unknown error at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    }
  }

  if (deviceCount == 0) {
    Serial.println("No I2C devices found\n");
  }
  else {
    Serial.println("Scanning complete\n");
  }
}




void GSM_TEST() {

 
  Serial.println("GSM TEST");
  delay(2000);

  timer1 = millis();
  Serial2.println("AT");
  while (millis() < timer1 + 2000) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+CPIN?");
  while (millis() < timer1 + 1500) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+GMR");
  while (millis() < timer1 + 1500) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+GSN");
  while (millis() < timer1 + 1500) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+CSQ");
  while (millis() < timer1 + 1500) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  Serial.println("GSM TEST DONE");
}

void LOW_POWER_MODE() {
  Serial.println("LOW POWER MODE ON");
  Serial.flush();

  delay(1000);
  SPI.end();
  delay(1000);
  Wire2.end();
  delay(1000);

  digitalWrite(LED_PIN, LOW);
  delay(1000);
  digitalWrite(BOOST_EN, LOW);
  delay(1000);
  digitalWrite(GSM_POWER, HIGH);
  delay(2000);
  LowPower.shutdown(16000);


  Serial.println("LOW POWER MODE OFF");
}
