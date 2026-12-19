#ifndef WIFI_BEACON_ATTACK_H
#define WIFI_BEACON_ATTACK_H

#include <Axius.h>
#include <Tools.h>

struct Pack {
    const char* name;
    uint8_t size;
    const char* const* ssids;
};

extern const char* PACK_WAR[26] PROGMEM;
extern const char* PACK_CHINA[18] PROGMEM;
extern const char* PACK_SHIZO[12] PROGMEM;
extern const char* PACK_RANSYMBOLS[16] PROGMEM;

extern const Pack M_SSID_PACKS[] PROGMEM;

class wifi_attacks {
public:
    wifi_attacks(Axius* axiusInstance) : axius(axiusInstance) {};

    void begin_singlenamewifispam(const char* ssid,        bool cooldown1sec_ = false, bool applyWPA2_ = false, uint8_t beaconsCount_ = 40);
    void begin_multiplenamewifispam(uint8_t ssidPackIndex, bool cooldown1sec_ = false, bool applyWPA2_ = false, uint8_t beaconsCount_ = 40);
    void stop_wifispam();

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