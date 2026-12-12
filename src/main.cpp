#include <Arduino.h>
#include <Axius.h>

Axius axius;

static ParameterDefinition shimmerParametersBuiltin[] = {
    // [name] [type] [default value object] [value size bytes] [0] [0] [is core parameter] [load state]
    { "flashlight.pwm", MemoryType::UINT8, new const uint8_t(5), 1, 0, 0, false, LOAD_ON_STARTUP},
};

#include "wifi_ap_scanner.h"
WIFIScanner scanner(&axius, 0x0000);

#include "wifi_beacon.h"
WIFIBeacon beacon(&axius, 0x0001);

#include "flashlight.h"
Flashlight flashlight(&axius, 0x0002);

//default deauther

//multiname beacon spam

#include "ir_remote.h"
IrRemoteMod irremote(&axius, 0x0003);

//Ibutton hack

//tamagochi

//oscilloscope

/*#include <memory_test.h>
memorytest mt(&axius);*/

void setup() {
    Serial.begin(115200);
    
    axius.setKeys(D2, D1, D7);
    axius.begin(DisplayType::SSD1306, D6, D5);
    axius.memory.initWrapperParameters(shimmerParametersBuiltin);

    axius.registerMode(&scanner);
    axius.registerMode(&beacon);
    axius.registerMode(&flashlight);
    axius.registerMode(&irremote);
    
}

void loop() {
    axius.tick();

    axius.render();

    axius.endTick();
}