#include "wifi_attacks.h"

void wifi_attacks::begin_singlenamewifispam(const char* ssid, bool cooldown1sec_, bool applyWPA2_, uint8_t beaconsCount_) {
    stop_singlenamewifispam();

    cooldown1sec = cooldown1sec_;
    applyWPA2 = applyWPA2_;
    beaconsCount = beaconsCount_;

    memcpy(mac, axius->wifi.prefix, 6);

    packets = new BeaconPacketConstructor[beaconsCount];

    uint8_t channel = 0;

    for (uint8_t i = 0; i < beaconsCount; i++) {
        if (++channel > 14 || i == 0) channel = 1;

        mac[5] = i;

        packets[i].setProperties(ssid, applyWPA2, i, mac, cooldown1sec, false);
        packets[i].setChannel(channel);
    }

    lastMacUpdate = millis();
}

void wifi_attacks::tick() {
    if (packets == nullptr) return;

    if (millis() - lastMacUpdate > 15000) {
        lastMacUpdate = millis();

        macSpecialByte++;

        for (uint8_t i = 0; i < beaconsCount; i++) {
            mac[4] = macSpecialByte;
            mac[5] = i;
            packets[i].setMac(mac);
        }
    }

    if (millis() - lastAttackSend > (cooldown1sec ? 1000 : 100)) {
        lastAttackSend = millis();

        for (uint8_t i = 0; i < beaconsCount; i++) {
            axius->wifi.setChannel(packets[i].getChannel());

            for (int k = 0; k < 3; k++) {
                bool sent = axius->wifi.sendWifiFrame(packets[i].getBytes(), packets[i].getPacketSize());

                if (applyWPA2) delay(2);
                else delay(1);

                if (sent) break;
            }
        }
    }
}

void wifi_attacks::stop_singlenamewifispam() {
    if (packets != nullptr) {
        for (uint8_t i = 0; i < beaconsCount; i++) {
            packets[i].manualDestructPacket();
        }

        delete[] packets;
        packets = nullptr;
    }
}