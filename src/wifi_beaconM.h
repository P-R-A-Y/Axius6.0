#ifndef beaconM_h
#define beaconM_h

#include <mode_base.h>
#include <Tools.h>
#include "wifi_attacks.h"

class WIFIBeaconM : public Mode {
public:
    WIFIBeaconM(Axius* axiusInstance, uint16_t ID, wifi_attacks* attack_module_) : Mode(axiusInstance, ID) {
        attack_module = attack_module_;
    };

    void tick() override;
    void render() override;
    void setup() override;

    const char* getName() const override {
        return "MultiName WIFI Spam";
    };

private:
    wifi_attacks* attack_module;
    uint8_t currentSSIDpack = 0;

    bool exitscreen = false;
    uint32_t exitScreenConfirmTime = 0;

    enum class State {
        PICK_NAMEPACK,
        ATTACK
    };

    State state = State::PICK_NAMEPACK;
};

#endif