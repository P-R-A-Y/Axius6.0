#ifndef beaconS_h
#define beaconS_h

#include <mode_base.h>
#include <Tools.h>
#include "wifi_attacks.h"

extern const uint8_t ssidCount;
extern const char* ssidPack[];

class WIFIBeaconS : public Mode {
public:
    WIFIBeaconS(Axius* axiusInstance, uint16_t ID, wifi_attacks* attack_module_) : Mode(axiusInstance, ID) {
        attack_module = attack_module_;
    };

    void tick() override;
    void render() override;
    void setup() override;

    const char* getName() const override {
        return "SingleName WIFI Spam";
    };

private:
    wifi_attacks* attack_module;
    uint8_t currentSSID = 0;

    bool exitscreen = false;
    uint32_t exitscreenConfirmTime = 0;

    enum class State {
        PICK_NAMEPACK,
        ATTACK
    };

    State state = State::PICK_NAMEPACK;
};

#endif