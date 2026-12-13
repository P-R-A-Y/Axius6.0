
#include <mode_base.h>

#pragma once
#include <Axius.h>
#include <IRsend.h>

#define IR_SEND_PIN D0

#include "TV_IR_DATAMINE.h" // Это дерьмо сжирает 40% памяти прошивки, это просто пиздец

IRsend irsend(IR_SEND_PIN);

RemoteControlEmulator readRemoteFromPROGMEM(uint8_t index) {
  RemoteControlEmulator remote;
  memcpy_P(&remote, &remoteControls[index], sizeof(RemoteControlEmulator));
  return remote;
}

ButtonEmulator readButtonFromPROGMEM(const RemoteControlEmulator& remote, uint8_t index) {
  ButtonEmulator button;
  memcpy_P(&button, &remote.buttons[index], sizeof(ButtonEmulator));
  return button;
}

void readStringFromPROGMEM(const char* source, char* destination, uint8_t maxLength) {
  strncpy_P(destination, source, maxLength - 1);
  destination[maxLength - 1] = '\0';
}

uint64_t reverseBits64(uint64_t value, uint8_t bits) {
  uint64_t result = 0;

  for (uint8_t i = 0; i < bits; i++) {
    result = (result << 1) | (value & 1ULL);
    value >>= 1;
  }

  return result;
}

bool validateRawButton(const ButtonEmulator& button) {
  if (!button.rawData || button.rawCount == 0 || button.frequency == 0) return false;

  if (button.dutyCycle <= 0.0f || button.dutyCycle > 1.0f) return false;

  for (uint32_t i = 0; i < button.rawCount; i += 2) {
    uint32_t duration = pgm_read_dword(&button.rawData[i]);

    if (duration == 0 || duration > 65535UL) return false;
  }

  return true;
}

bool sendRawButton(const ButtonEmulator& button) {
  if (!validateRawButton(button)) return false;

  uint8_t duty = (uint8_t)(button.dutyCycle * 100.0f + 0.5f);

  irsend.enableIROut(button.frequency, duty);

  for (uint32_t i = 0; i < button.rawCount; i++) {
    uint32_t duration = pgm_read_dword(&button.rawData[i]);

    if (duration == 0) continue;

    if ((i & 1) == 0) irsend.mark((uint16_t)duration);
    else irsend.space(duration);
  }

  irsend.space(10000);

  return true;
}

bool sendParsedButton(const ButtonEmulator& button) {
  if (button.bits == 0 || button.bits > 64) return false;

  if (!button.hasFrame) return false;

  switch (button.protocol) {
    case NEC_:
      if (button.bits != 32) return false;

      irsend.sendNEC(button.frame, 32, 0);
      return true;
    case NECext_:
      if (button.bits != 32) return false;

      irsend.sendNEC(button.frame, 32, 0);
      return true;
    default:
      return false;
  }
}

bool sendButton(const ButtonEmulator& button) {
  switch (button.type) {
    case BUTTON_RAW:
      return sendRawButton(button);
    case BUTTON_PARSED:
      return sendParsedButton(button);
    default:
      return false;
  }
}

// --------------------------------------------------
// MODE
// --------------------------------------------------

class IrRemoteMod : public Mode {
public:
  IrRemoteMod(Axius* axiusInstance, uint16_t ID) : Mode(axiusInstance, ID) {
    pinMode(IR_SEND_PIN, OUTPUT);
    digitalWrite(IR_SEND_PIN, LOW);
    irsend.begin();
  };

  void setup() override {
    RemContrlsMax = sizeof(remoteControls) / sizeof(remoteControls[0]);
    state = 0;
    ButtonCursor = 0;
    axius->wifi.endWIFI();
  };

  const char* getName() const {
    return "IR remote";
  };

  void render() {
    axius->requestDisplayUpdate();

    if (state == 3 || state == 4) {
      axius->drawTextC("Sending command...", 0);
    }
  }

  void tick() override {
    if (state == 0) {
      axius->addListItem("Exit");
      for (uint8_t i = 0; i < RemContrlsMax; i++) {
        RemoteControlEmulator remote = readRemoteFromPROGMEM(i);
        char name[32];
        readStringFromPROGMEM(remote.name, name, sizeof(name));
        axius->addListItem(name);
      }
      axius->openList();
      state = 1;
    } else if (state == 1) {
      if (axius->isItemSelected()) {
        uint8_t selected = axius->getSelectedItemIndex();
        if (selected == 0) {
          axius->tomenu();
          return;
        }
        RemTypeCursor = selected - 1;
        axius->closeList();

        axius->addListItem("Back");
        RemoteControlEmulator remote = readRemoteFromPROGMEM(RemTypeCursor);
        for (uint8_t i = 0; i < remote.buttonCount; i++) {
          ButtonEmulator button = readButtonFromPROGMEM(remote, i);
          char name[32];
          readStringFromPROGMEM(button.buttonName, name, sizeof(name));
          axius->addListItem(name);
        }
        axius->openList();
        state = 2;
      }
    } else if (state == 2) {
      if (axius->isItemSelected()) {
        uint8_t selected = axius->getSelectedItemIndex();
        if (selected == 0) {
          state = 0;
          axius->closeList();
          return;
        }
        ButtonCursor = selected - 1;
        state = 3;
      }
    } else if (state == 3) {
      RemoteControlEmulator remote = readRemoteFromPROGMEM(RemTypeCursor);
      ButtonEmulator button = readButtonFromPROGMEM(remote, ButtonCursor);

      bool success = sendButton(button);
      if (!success) {
        // Пока просто возвращаемся в список.
      }

      state = 4;
    } else if (state == 4) state = 2;
  };

private:
  uint8_t state = 0;

  uint8_t RemTypeCursor = 0;
  uint8_t ButtonCursor = 0;
  uint8_t RemContrlsMax = 0;
};
