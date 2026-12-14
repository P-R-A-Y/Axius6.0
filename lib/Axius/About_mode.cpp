#include "About_mode.h"
#include "Axius.h"
#include "Tools.h"

void About::setup() {}

const char* About::getName() const {
    return "About";
}

void About::render() {
    axius->requestDisplayUpdate();
    axius->drawTextC("Powered by Axius 6.0", 0);
    char buff[18];
    Tools::strmac(axius->wifi.prefix, buff);
    axius->drawTextC(buff, 1);
    
    axius->drawTextC("press OK to exit", 4);
}

void About::tick() {
    if (axius->isKeyPressed(KEYS::OK)) axius->tomenu();
    
    axius->resetKeys();
}