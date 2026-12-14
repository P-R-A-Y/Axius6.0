#include "wifi_beacon.h"
#include <Axius.h>
#include <Tools.h>

const uint8_t ssidCount PROGMEM = 8;
const char* ssidPack[] PROGMEM = {
    "www.pray-xdd.ru",
    "DESTROYTHISWORLD",
    "R A Z' E B A T O R",

    "И3И ИHET {i}",
    "TOILET SPY CAM {i}",
    "Y MEHЯ {i} IQ",

    "𓀿 <- saddam hussein",
    "42 БРАТУХА",
};

void WIFIBeacon::setup() {
    axius->wifi.beginFreedomWIFI();

    axius->openList();

    char name[33];
    for (uint8_t i = 0; i < ssidCount; i++) {
        Tools::readPROGMEMCString(ssidPack[i], name, sizeof(name));
        axius->addListItem(name);
    }
}

void WIFIBeacon::render() {
    if (state == State::ATTACK) {
        axius->drawTextCenterC("> ATTACK <", 0);

        if (exitscreen) axius->drawTextC("exit? [OK] - confirm", 4);
        else            axius->drawTextC("[OK] - exit", 4);
    }
}

void WIFIBeacon::tick() {
    if (state == State::PICK_NAMEPACK) {
        if (axius->isItemSelected()) {
            currentSSID = axius->getSelectedItemIndex();
            axius->closeList();
            axius->setAutoScreenUpdate(1000);

            char name[33];
            Tools::readPROGMEMCString(ssidPack[currentSSID], name, sizeof(name));

            attack_module->begin_singlenamewifispam(name);

            state = State::ATTACK;

            axius->requestDisplayUpdate();
            axius->resetKeys();
        }
    }
    else if (state == State::ATTACK) {
        attack_module->tick();

        if (millis() - exitscreenConfirmTime > 1500) {
            exitscreen = false;
            axius->requestDisplayUpdate();
        }

        if (axius->isKeyPressed(KEYS::OK)) {
            axius->requestDisplayUpdate();

            if (exitscreen) {
                attack_module->stop_singlenamewifispam();
                state = State::PICK_NAMEPACK;
                axius->tomenu();
            }
            else {
                exitscreenConfirmTime = millis();
                exitscreen = true;
            }
        }

        axius->resetKeys();
    }
}