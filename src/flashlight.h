#pragma once
#include "mode_base.h"
#include <Axius.h>
#include <Tools.h>

class Flashlight : public Mode {
public:
  Flashlight(Axius* axiusInstance, uint16_t ID) : Mode(axiusInstance, ID) {
    pinMode(ledpin, OUTPUT);
    pinMode(laserpin, OUTPUT);
    analogWrite(ledpin, 0);
    digitalWrite(laserpin, LOW);
  };

  const char* const* getRequiredParameters() override { return nullptr; };
  uint8_t getRequiredParametersCount() override { return 0; };

  void setup() override {
    //axius->endWIFI();
    // TODO pwm = axius->.getParameterByte("flashlight_pwm", pwmLevels);
    analogWrite(ledpin, 0);
    digitalWrite(laserpin, LOW);
  }

  const char* getName() const override {
    return "Flashlight";
  }

  void render() override {
    char buf[32];
    if (!inPwm) {
        axius->drawTextSelectorC("exit", 0, cursor == 0);

        snprintf(buf, sizeof(buf), "flashlight: %s", isFlash ? "true" : "false");
        axius->drawTextSelectorC(buf, 1, cursor == 1);
        snprintf(buf, sizeof(buf), "blink: %s", isBlink ? "true" : "false");
        axius->drawTextSelectorC(buf, 2, cursor == 2);
        snprintf(buf, sizeof(buf), "laser: %s", isLaser ? "true" : "false");
        axius->drawTextSelectorC(buf, 3, cursor == 3);
    }

    snprintf(buf, sizeof(buf), "PWM: %d", pwm);
    axius->drawTextSelectorC(buf, 4, cursor == 4);

    uint8_t blobY = axius->getRowHeight() * 4 + axius->getColumnTopShift();
    for (uint8_t i = 0; i < pwm; i++) {
      axius->unsafeGetSSD1306Display().fillRect(47 + (i * 5), blobY, 3, axius->getRowHeight() - 1, WHITE);
    }
  }

  void tick() override {
    if (isBlink) {
      if (Tools::blinkNow(50)) {
        analogWrite(ledpin, 0);
        digitalWrite(laserpin, LOW);
      } else {
        if (isFlash) analogWrite(ledpin, pwm * deltaPwm);
        if (isLaser) digitalWrite(laserpin, HIGH);
      }
    } else {
      if (isFlash) analogWrite(ledpin, pwm * deltaPwm);
      else analogWrite(ledpin, 0);

      if (isLaser) digitalWrite(laserpin, HIGH);
      else digitalWrite(laserpin, LOW);
    }

    if (axius->isKeyPressed(KEYS::OK)) {
      axius->requestDisplayUpdate();
      if (cursor == 0) {
        axius->tomenu();
        analogWrite(ledpin, 0);
        digitalWrite(laserpin, LOW);
      } else if (cursor == 1) {
        isFlash = !isFlash;
      } else if (cursor == 2) {
        isBlink = !isBlink;
      } else if (cursor == 3) {
        isLaser = !isLaser;
      } else if (cursor == 4) {
        inPwm = !inPwm;
        if (!inPwm) {
          // TODO axius->MGR.setParameterByte("flashlight_pwm", pwm);
        }
      }
    }

    if (axius->isKeyPressed(KEYS::UP)) {
      axius->requestDisplayUpdate();
      if (inPwm) {
        if (pwm < pwmLevels) pwm++;
      } else {
        cursor = (cursor + 1) % 5;
      }
    }

    if (axius->isKeyPressed(KEYS::DOWN)) {
      axius->requestDisplayUpdate();
      if (inPwm) {
        if (pwm > 1) pwm--;
      } else {
        cursor = (cursor == 0) ? 4 : (cursor - 1);
      }
    }
  }

private:
  const int ledpin = D8, laserpin = D4;
  uint8_t pwm = 5;
  uint8_t cursor = 0;
  const uint8_t pwmLevels = 10;
  const float deltaPwm = 255.0 / pwmLevels;
  bool inPwm = false, isFlash = false, isBlink = false, isLaser = false;
};