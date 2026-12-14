/*
   EC-M12-BC-C6-C-B
*/

#include <SPI.h>
#include "SD.h"
#include <STM32LowPower.h>

#define GSM_POWER PA1
#define GSM_TX PA2
#define GSM_RX PA3

#define MISO_PIN PA6
#define MOSI_PIN PA7
#define SCLK_PIN PA5

#define RS485_RX PB7
#define RS485_TX PB6
#define FC       PB4

#define BOOST_EN PA4

#define BAT_READ PB1

#define LED PB2


// SD Paramerters
#define SD_chipSelect PB0
Sd2Card card;
SdVolume volume;
SdFile root;

HardwareSerial Serial2(GSM_RX, GSM_TX);
HardwareSerial Serial1(RS485_RX, RS485_TX);

#define ADC_VREF 5.55     // STM32 internal reference
#define ADC_MAX  1023.0
#define DIVIDER   2.0

// GSM test
bool gsmTestDone = false;
unsigned long int timer1 = 0;
unsigned long adcTimer = 0;

void setup() {

  Serial.begin(9600);
  delay(500);

  pinMode(BOOST_EN, OUTPUT);
  pinMode(GSM_POWER, OUTPUT);
  pinMode(FC, OUTPUT);
  digitalWrite(FC, HIGH);

  pinMode(LED, OUTPUT);

  Serial.println("EC-M12-BC-C6-C-B");

  Serial1.begin(9600);            // RS485
  delay(100);

  Serial2.begin(9600);
  delay(100);

  digitalWrite(BOOST_EN, HIGH);
  delay(100);

  SPI.begin();
  delay(1000);

  LowPower.begin();

  digitalWrite(GSM_POWER, HIGH);   // Set GSM_RESET pin LOW to reset
  delay(200);                     // Hold reset for 200ms
  digitalWrite(GSM_POWER, LOW);  // Release reset
  delay(2000);


  SD_CHECK();
  delay(1000);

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

}

void loop() {

  // ================= RS485 TRANSMIT =================
  digitalWrite(FC, HIGH);     // TX mode
  delay(100);

  Serial1.println("RS485 01 SUCCESS");

  delay(100);
  digitalWrite(FC, LOW);      // RX mode

  while (Serial1.available()) {
    char c = Serial1.read();
    Serial.write(c);
  }



// ================= LED =================

digitalWrite(LED, HIGH);
delay(150);
digitalWrite(LED, LOW);
delay(150);
// ================= BATTERY READ =================
int raw = analogRead(BAT_READ);

float adcV = (raw * ADC_VREF) / ADC_MAX;
float batV = adcV *  DIVIDER;

Serial.print("Bat Raw: ");
Serial.print(raw);
Serial.print("  Voltage: ");
Serial.println(batV, 2);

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


void LOW_POWER_MODE() {
  Serial.println("LOW POWER MODE ON");
  Serial.flush();

  delay(1000);
  SPI.end();
  delay(1000);

  digitalWrite(BOOST_EN, LOW);
  delay(1000);
  digitalWrite(GSM_POWER, HIGH);
  delay(2000);
  LowPower.shutdown(16000);

  Serial.println("LOW POWER MODE OFF");

}

void GSM_TEST() {

  if (gsmTestDone) {
    return;   // Already tested, don't run again
  }

  gsmTestDone = true;

  Serial.println("GSM TEST");
  delay(2000);

  timer1 = millis();
  Serial2.println("AT");
  while (millis() < timer1 + 1000) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+CPIN?");
  while (millis() < timer1 + 1000) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+GMR");
  while (millis() < timer1 + 1000) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+GSN");
  while (millis() < timer1 + 1000) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  timer1 = millis();
  Serial2.println("AT+CSQ");
  while (millis() < timer1 + 1000) {
    while (Serial2.available()) {
      Serial.write(Serial2.read());
    }
  }

  Serial.println("GSM TEST DONE");
}
