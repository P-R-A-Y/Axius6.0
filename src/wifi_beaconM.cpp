#include "wifi_beaconM.h"

void WIFIBeaconM::setup() {
    axius->wifi.beginFreedomWIFI();

    axius->openList();

    char name[33];
    for (uint8_t i = 0; i < 4; i++) {
        Tools::readPROGMEMCString(M_SSID_PACKS[i].name, name, sizeof(name));
        axius->addListItem(name);
    }
}

void WIFIBeaconM::render() {
    if (state == State::ATTACK) {
        axius->drawTextCenterC("> ATTACK <", 0);

        if (exitscreen) axius->drawTextC("exit? [OK] - confirm", 4);
        else            axius->drawTextC("[OK] - exit", 4);
    }
}

void WIFIBeaconM::tick() {
    if (state == State::PICK_NAMEPACK) {
        if (axius->isItemSelected()) {
            currentSSIDpack = axius->getSelectedItemIndex();
            axius->closeList();
            axius->setAutoScreenUpdate(1000);

            attack_module->begin_multiplenamewifispam(currentSSIDpack);

            state = State::ATTACK;

            axius->requestDisplayUpdate();
            axius->resetKeys();
        }
    } else if (state == State::ATTACK) {
        attack_module->tick();

        if (millis() - exitScreenConfirmTime > 1500) {
            exitscreen = false;
            axius->requestDisplayUpdate();
        }

        if (axius->isKeyPressed(KEYS::OK)) {
            axius->requestDisplayUpdate();

            if (exitscreen) {
                attack_module->stop_wifispam();
                state = State::PICK_NAMEPACK;
                axius->tomenu();
            } else {
                exitScreenConfirmTime = millis();
                exitscreen = true;
            }
        }

        axius->resetKeys();
    }
}