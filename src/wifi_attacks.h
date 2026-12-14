#ifndef WIFI_BEACON_ATTACK_H
#define WIFI_BEACON_ATTACK_H

#include <Axius.h>
#include <Tools.h>

class wifi_attacks {
public:
    wifi_attacks(Axius* axiusInstance) : axius(axiusInstance) {};

    void begin_singlenamewifispam(const char* ssid, bool cooldown1sec = false, bool applyWPA2 = false, uint8_t beaconsCount = 40);
    void stop_singlenamewifispam();

    void tick();
private:
    Axius* axius;

    bool cooldown1sec = false;
    bool applyWPA2 = false;
    uint8_t beaconsCount = 40;

    BeaconPacketConstructor* packets = nullptr;

    uint32_t lastAttackSend = 0;
    uint32_t lastMacUpdate = 0;

    uint8_t macSpecialByte = 0x00;
    uint8_t mac[6];
};

#endif