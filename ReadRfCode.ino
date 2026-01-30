/*************************************************
 * RF CODE SCANNER (IMPROVED)
 * Board : Arduino Nano 328P
 * RX    : RXB6 433 MHz
 * Lib   : RC-Switch
 *
 * Purpose:
 *  - Read real RF code from 433 MHz remote
 *  - Show full RF parameters for real use
 *  - Use code for RF_CMD_xxx mapping
 *************************************************/

#include <RCSwitch.h>

#define RF_RX_PIN 3        // ขา DATA จาก RXB6 (INT0)
#define RF_DEBOUNCE_MS 300  // กันสัญญาณยิงซ้ำจากรีโมท

RCSwitch rf;

// ตัวแปรกันค่าเด้ง
unsigned long lastValue = 0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(9600);
  rf.enableReceive(digitalPinToInterrupt(RF_RX_PIN));

  Serial.println(F("================================"));
  Serial.println(F("     RF CODE SCANNER READY"));
  Serial.println(F(" Board : Arduino Nano 328P"));
  Serial.println(F(" RX    : RXB6 433 MHz"));
  Serial.println(F("================================"));
  Serial.println(F("Press remote buttons...\n"));
}

void loop() {
  if (!rf.available()) return;

  unsigned long value = rf.getReceivedValue();
  unsigned long now = millis();

  // กรณีรับไม่ได้จริง
  if (value == 0) {
    Serial.println(F("[RF] Unknown encoding"));
    rf.resetAvailable();
    return;
  }

  // กันค่าเด้ง / ยิงซ้ำ
  if (value == lastValue && (now - lastTime) < RF_DEBOUNCE_MS) {
    rf.resetAvailable();
    return;
  }

  lastValue = value;
  lastTime = now;

  // แสดงข้อมูล RF ครบ
  Serial.println(F("----------- RF FRAME -----------"));

  Serial.print(F("DEC : "));
  Serial.println(value);

  Serial.print(F("HEX : 0x"));
  Serial.println(value, HEX);

  Serial.print(F("BITS: "));
  Serial.println(rf.getReceivedBitlength());

  Serial.print(F("PROTO: "));


  
  Serial.println(rf.getReceivedProtocol());

  Serial.print(F("PULSE: "));
  Serial.print(rf.getReceivedDelay());
  Serial.println(F(" us"));

  Serial.println(F("--------------------------------\n"));

  rf.resetAvailable();
}
