#include <Arduino.h>
#include <Axius.h>

Axius axius;

#include "wifi_ap_scanner.h"
WIFIScanner scanner(&axius, 0x0000);

#include "wifi_beacon.h"
WIFIBeacon beacon(&axius, 0x0001);

#include "flashlight.h"
Flashlight flashlight(&axius, 0x0002);

//default deauther

//multiname beacon spam

//IR hack

//Ibutton hack

//tamagochi

//oscilloscope

/*#include <memory_test.h>
memorytest mt(&axius);*/

void setup() {
  Serial.begin(115200);
  
  axius.setKeys(D2, D1, D7);
  axius.begin(DisplayType::SSD1306, D6, D5);

  axius.registerMode(&scanner);
  axius.registerMode(&beacon);
  axius.registerMode(&flashlight);
  //axius.registerMode(&mt);
}

void loop() {
  axius.tick();

  axius.render();

  axius.endTick();
}