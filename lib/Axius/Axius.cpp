#include <Axius.h>
#include <cstring>

Axius* Axius::instance = nullptr;

//-------------------BASE-------------------

void Axius::begin(DisplayType displayType, uint8_t SCL, uint8_t SDA) {
    currentDisplayType = displayType;
    scl = SCL;
    sda = SDA;

    Wire.begin(sda, scl);
    Wire.setClock(400000);

    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.setTextWrap(false);
    display.clearDisplay();
    
    instance = this;
    //tomenu();
}

void Axius::tick() {
    updateKeys();

    if (currentState == globalState::FIRSTTICK) {
        //drawText("booting up", 0);
        registerMode(&aboutMode);
        memory.setup();
        tomenu();
        requestDisplayUpdate();
        return;
    }
    if (currentState == globalState::MAINMENU) {
        //requestDisplayUpdate();
        if (isItemSelected()) {
            memory.setParameter("menu.cursor", &ItemCursor, 1);
            memory.setParameter("menu.offset", &listScrollOffset, 1);

            currentMode = getSelectedItemIndex();
            currentState = globalState::INMODE;
            closeList();
            setAutoScreenUpdate(0);
            modes[currentMode]->setup();
            requestDisplayUpdate();
        }
    }
    if (currentState == globalState::INMODE) {
        modes[currentMode]->tick();
    }

    if (screenUpdateTime != 0 && millis()-lastScreenUpdate > screenUpdateTime) {
        requestDisplayUpdate();
    }

    if (isListVisible) {
        if (listItemOffsets.empty()) {
            //drawText("list is empty", 0);
            return;
        }
        if (isKeyPressed(KEYS::UP) && static_cast<size_t>(ItemCursor) + 1 < listItemOffsets.size()) {
            requestDisplayUpdate();
            ItemCursor++;
            if (listItemOffsets.size() > MAX_ITEMS_FIT_IN_SCREEN) {
                if (ItemCursor + 1 - listScrollOffset > MAX_ITEMS_FIT_IN_SCREEN) listScrollOffset++;
            }
        }

        if (isKeyPressed(KEYS::DOWN) && ItemCursor > 0) {
            requestDisplayUpdate();
            ItemCursor--;
            if (listItemOffsets.size() > MAX_ITEMS_FIT_IN_SCREEN) {
                if (ItemCursor + 1 == listScrollOffset) listScrollOffset--;
            }
        }

        if (isKeyPressed(KEYS::OK)) {
            requestDisplayUpdate();
            isSelectionConfirmed = true;
            pickedItemIndex = ItemCursor;
        }
    }
}

void Axius::render() {
    if (!updateRequested) return;
    display.clearDisplay();

    if (currentState == globalState::FIRSTTICK) {
        drawTextC("booting up", 0);
    } else if (currentState == globalState::INMODE) {
        modes[currentMode]->render();
    }

    if (isListVisible) {
        if (listItemOffsets.empty()) {
            drawTextC("list is empty", ITEMS_ROW_MARGIN);
        } else {
            for (uint8_t i = 0; i < min(listItemOffsets.size() - listScrollOffset, (std::size_t)MAX_ITEMS_FIT_IN_SCREEN); i++) {
                drawTextSelectorC(
                    listTextBuffer.data() + listItemOffsets[i + listScrollOffset],
                    i + ITEMS_ROW_MARGIN,
                    i + listScrollOffset == ItemCursor
                );
            }
        }
    }

    updateRequested = false;
    frameReady = true;
}

void Axius::endTick() {
    if (frameReady) {
        display.display();
        frameReady = false;
    }
}



void Axius::registerMode(Mode* mode) {
    modes.push_back(mode);
}

void Axius::tomenu() {
    currentState = globalState::MAINMENU;

    if (isListVisible) closeList();

    listItemOffsets.reserve(modes.size());

    for (Mode* mode : modes) {
        addListItem(mode->getName());
    }

    uint8_t cursor = 0, offset = 0;
    memory.getParameter("menu.cursor", &cursor, 1);
    memory.getParameter("menu.offset", &offset, 1);
    /*Serial.println("========");
    Serial.println(cursor);
    Serial.println(offset);*/
    /*if (cursor > modes.size()) {
        cursor = 0;
        offset = 0;
    }*/
    setListCursor(cursor, offset);

    openList();

    up_key_state = 0;
    down_key_state = 0;
    ok_key_state = 0;

    wifi.endWIFI(); // WIFI не работает в меню

    setAutoScreenUpdate(0);
}


//-------------------ITEMS DISPLAYING-------------------

void Axius::openList() {
    isListVisible = true;
    requestDisplayUpdate();
    MAX_ITEMS_FIT_IN_SCREEN = DEAFULT_MAX_ITEMS_FIT_IN_SCREEN;
    ITEMS_ROW_MARGIN = 0;
}

void Axius::openList(uint8_t maxLines, uint8_t startRow) {
    isListVisible = true;
    requestDisplayUpdate();
    MAX_ITEMS_FIT_IN_SCREEN = maxLines;
    ITEMS_ROW_MARGIN = startRow;
}

void Axius::setListCursor(uint8_t cursor, uint8_t offset) {
    ItemCursor = cursor;
    listScrollOffset = offset;
}

void Axius::closeList() {
    listTextBuffer.clear();
    listTextBuffer.shrink_to_fit();

    listItemOffsets.clear();
    listItemOffsets.shrink_to_fit();

    ItemCursor = 0;
    listScrollOffset = 0;
    isSelectionConfirmed = false;
    pickedItemIndex = 0;
    MAX_ITEMS_FIT_IN_SCREEN = 5;
    ITEMS_ROW_MARGIN = 0;

    isListVisible = false;

    requestDisplayUpdate();
}

void Axius::addListItem(const char* param) {
    if (!param) return;

    uint16_t offset = listTextBuffer.size();

    listItemOffsets.push_back(offset);
    listTextBuffer.insert(listTextBuffer.end(), param, param + strlen(param) + 1);

    requestDisplayUpdate();
}

void Axius::setDisplayingItems(const char* const params[], uint8_t count) {
    listItemOffsets.reserve(listItemOffsets.size() + count);

    for (uint8_t i = 0; i < count; i++) {
        addListItem(params[i]);
    }

    requestDisplayUpdate();
}

void Axius::setDisplayingItems(const std::vector<const char*>& params) {
    listItemOffsets.reserve(listItemOffsets.size() + params.size());

    for (const char* s : params) {
        addListItem(s);
    }

    requestDisplayUpdate();
}





//-------------------KEYS-------------------

void Axius::setKeys(uint8_t Y_up, uint8_t Z_down, uint8_t X_ok) {
    up_key_pin = Y_up;
    down_key_pin = Z_down;
    ok_key_pin = X_ok;

    pinMode(up_key_pin, INPUT_PULLUP);
    pinMode(down_key_pin, INPUT_PULLUP);
    pinMode(ok_key_pin, INPUT_PULLUP);
}

void Axius::updateKey(int voltage, uint8_t& state, uint32_t& pressedAt, uint32_t& lastRepeat, bool& repeatEvent, bool& repeated) {
    if (voltage == LOW && state == 0) {
        state = 1;
        pressedAt = millis();
        lastRepeat = millis();
        repeatEvent = false;
        repeated = false;
    } else if (voltage == HIGH && state == 1) {
        state = repeated ? 0 : 2;
        repeatEvent = false;
    } else if (voltage == LOW && state == 1) {
        uint32_t heldTime = millis() - pressedAt;

        if (heldTime >= HOLDTIME) {
            uint32_t rampTime = 2000 - HOLDTIME;
            uint32_t rampProgress = min(heldTime - HOLDTIME, rampTime);

            uint32_t cooldown = MIN_HOLD_COOLDOWN - ((MIN_HOLD_COOLDOWN - MAX_HOLD_COOLDOWN) * rampProgress / rampTime);

            if (millis() - lastRepeat >= cooldown) {
                lastRepeat = millis();
                repeatEvent = true;
                repeated = true;
            }
        }
    }
};

void Axius::updateKeys() {
    //0 - не нажата
    //1 - нажата и удерживается
    //2 - отпущена, но состояние еще не считано

    int voltageUP = digitalRead(up_key_pin);
    int voltageDOWN = digitalRead(down_key_pin);
    int voltageOK = digitalRead(ok_key_pin);

    updateKey(voltageUP, up_key_state, up_key_pressed_at, up_key_last_repeat, up_key_repeat, up_key_repeated);
    updateKey(voltageDOWN, down_key_state, down_key_pressed_at, down_key_last_repeat, down_key_repeat, down_key_repeated);
    updateKey(voltageOK, ok_key_state, ok_key_pressed_at, ok_key_last_repeat, ok_key_repeat, ok_key_repeated);
}


bool Axius::isKeyPressed(KEYS key) {
    if ((key == KEYS::DOWN || key == KEYS::Z) && (down_key_state == 2 || down_key_repeat)) {
        down_key_state = down_key_state == 2 ? 0 : down_key_state;
        down_key_repeat = false;
        return true;
    }
    if ((key == KEYS::UP || key == KEYS::Y) && (up_key_state == 2 || up_key_repeat)) {
        up_key_state = up_key_state == 2 ? 0 : up_key_state;
        up_key_repeat = false;
        return true;
    }
    if ((key == KEYS::OK || key == KEYS::X) && (ok_key_state == 2 || ok_key_repeat)) {
        ok_key_state = ok_key_state == 2 ? 0 : ok_key_state;
        ok_key_repeat = false;
        return true;
    }
    return false;
}

void Axius::resetKeys() {
    if (ok_key_state   == 2) ok_key_state = 0;
    if (up_key_state   == 2) up_key_state = 0;
    if (down_key_state == 2) down_key_state = 0;

    ok_key_repeat = false;
    up_key_repeat = false;
    down_key_repeat = false;
}






//-------------------TEXT DISPLAY-------------------

void Axius::drawTextC(const char* text, uint8_t row) {
    display.setTextColor(WHITE);
    uint8_t y = COLUMN_TOP_SHIFT + row * ROW_HEIGHT;
    display.setCursor(0,y);
    display.print(text);
}

void Axius::drawTextCenterC(const char* text, uint8_t row) {
    display.setTextColor(WHITE);
    uint8_t y = COLUMN_TOP_SHIFT + row * ROW_HEIGHT;

    int16_t buff;
    uint16_t textWidth, ubuff;
    display.getTextBounds(text, 0, 0, &buff, &buff, &textWidth, &ubuff);

    display.setCursor(128/2 - textWidth/2,y);
    display.print(text);
}

void Axius::drawTextSelectorC(const char* text, uint8_t row, bool isSelected) {
    display.setTextColor(WHITE);
    uint8_t y = COLUMN_TOP_SHIFT + row * ROW_HEIGHT;
    if (isSelected) {
        display.drawFastVLine(0, y, 7, WHITE);
        display.drawFastVLine(1, y, 7, WHITE);
    }
    display.setCursor(3,y);
    display.print(text);
}