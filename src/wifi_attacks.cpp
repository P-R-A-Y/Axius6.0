#include "wifi_attacks.h"

void wifi_attacks::begin_singlenamewifispam(const char* ssid, bool cooldown1sec_, bool applyWPA2_, uint8_t beaconsCount_) {
    stop_wifispam();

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

void wifi_attacks::begin_multiplenamewifispam(uint8_t ssidPackIndex, bool cooldown1sec_, bool applyWPA2_, uint8_t beaconsCount_) {
    stop_wifispam();

    cooldown1sec = cooldown1sec_;
    applyWPA2 = applyWPA2_;
    beaconsCount = beaconsCount_;

    memcpy(mac, axius->wifi.prefix, 6);

    packets = new BeaconPacketConstructor[beaconsCount];

    uint8_t channel = 0, ssidIndex = 0;

    for (uint8_t i = 0; i < beaconsCount; i++) {
        if (++channel > 14 || i == 0) channel = 1;
        mac[5] = i;

        Pack pack;
        memcpy_P(&pack, &M_SSID_PACKS[ssidPackIndex], sizeof(Pack));

        if (ssidIndex == pack.size) ssidIndex = 0;

        const char* ssid = (const char*)pgm_read_ptr(&pack.ssids[ssidIndex]);

        char name[33];
        Tools::copyCStringFromPROGMEM(ssid, name, sizeof(name));

        packets[i].setProperties(name, applyWPA2, i, mac, cooldown1sec, false);
        packets[i].setChannel(channel);

        ssidIndex++;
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

void wifi_attacks::stop_wifispam() {
    if (packets != nullptr) {
        for (uint8_t i = 0; i < beaconsCount; i++) {
            packets[i].manualDestructPacket();
        }

        delete[] packets;
        packets = nullptr;
    }
}









const char* PACK_WAR[26] PROGMEM = {
    "JUST A WAR IN UR WIFI LIST", "WE'RE NOT HERE FOR LONG",
    "💥🔥💥🔥💥",                "💥╾━╤デ︻(˙w˙ )",         "-_o)╦̵̵̿╤─💥----",
    "(⌐*_*)▄︻デ═一💥",           "💥╾━╤デ╦︻ඞා",            "(◡◕v◕)ᑐ🝐✩✩✩✩",

    "💣 °。｡ヾ(>_<*)",            "    💥(◣_◢)💥",         "▄︻デ══━一💥",
    "(╯°o°)╯︵┻━┻",               "🔥🔥ψ('w')ψ🔥🔥",         "(づ￣ 3￣)づ💣🏠🔥",
    "🎇┗( T﹏T )┛🎇",            "( `o')>--💥 -------🔥",     "🔥🏚🔥🏢🔥🏨🔥🏛🔥",

    "💥 💔(+_+) (х_х)",          "    ( ✖╭╮✖ )",           "🔥🔥    (･_├┬┴┬┴",
    "- - - -🔫(￣-￣ﾒ)",          " \(O_o)/",                 "💥▓ (°◡°) ▓🔥",
    "( • )( • )ԅ(≖‿≖ԅ)",        "┌(>_< )┘  Q(`⌒´Q)",       "𓀿 saddam hussein",
};
const char* PACK_CHINA[18] PROGMEM = {
    "CЛABA KИТАЮ", "БОЖЕ XPAHИ КИТАЙ", "CПACИ6O BAM KИTAЙЦЫ", "🔴🟡🔴🔴",
    "# 🔴🟡🔴🔴", "# 🔴🟡🔴🔴", "# 🔴🟡🔴🔴",
    
    "-0 The red sun in the sky", "0 so red",
    "1 The sun in our hearts", "2 is Mao Zedong",

    "3 He leads us to liberation", 
    "4 The people stand up", "5 and become masters",
    "6 One by one, especially",
    
    "7 Oh, and oh, especially", 
    "8 The people stand up",
    "9 and become masters"
};
const char* PACK_SHIZO[12] PROGMEM = {
    "☣ ПPOBODNTCЯ O4ИCTKA ☣", "COXPAHЯЙTE☢CПOKOЙCTBNE", "OЧИCTKA⊕P∆DIOЭФИPA",
    "⸸ БOГ BAC HE CПACET ✞", "OHN M0┌YT YCLЫШATb∅",  "AHTEHHЫ ПPNHOCЯT БOЛЬ",
    "🗺 HE OTBEЧAЙTE ИM ⚠", "BOЛHЫ ЭTO ATTPAKTOP 𒅒", "⋢ 3AГЛYШNTE ∅ ШYM Ω",
    "☬ OHИ ИДYT ☬",         "✹ ПЛAHETA ❂ PЯDOM ∓",    "⋢ OHN ⋩ CPEДИ ༆ BAC ℥",
};
const char* PACK_RANSYMBOLS[16] PROGMEM = {
    "▒ ▒ ▒ ▒ ▒ ▒ ▒ ▒ ▒",             "⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ",    "∑ ∑ ∑ ∑ ∑ ∑ ∑ ∑ ∑", "𝄃𝄃𝄂𝄂𝄀𝄁",
    "∰ ∰ ∰ ∰ ∰ ∰ ∰ ∰ ∰", "🖥 🖥 🖥 🖥 🖥",             "🛰 🛰 🛰 🛰 🛰",
    "⛛ ⛛ ⛛ ⛛ ⛛ ⛛ ⛛ ⛛ ⛛",      "⛯ ⛯ ⛯ ⛯ ⛯ ⛯ ⛯ ⛯ ⛯", "⚐ ⚑ ⚐ ⚑ ⚐ ⚑ ⚐ ⚑ ⚐",
    "〄 〄 〄 〄 〄 〄 〄 〄 〄",      "🔘 🔘 🔘 🔘 🔘",         "✇ ✇ ✇ ✇ ✇ ✇ ✇ ✇ ✇",
    "✉ ✉ ✉ ✉ ✉ ✉ ✉ ✉ ✉",      "☬ ☬ ☬ ☬ ☬ ☬ ☬ ☬ ☬",     "⟴ ⟴ ⟴ ⟴ ⟴ ⟴ ⟴ ⟴ ⟴"
};

const Pack M_SSID_PACKS[] PROGMEM { //если будет добавлен еще один массив, поменяй количество в строке 9 файла wifi_beaconM.cpp
    {"WIFI_WAR", 26, PACK_WAR},
    {"RED SUN IN THE SKY", 18, PACK_CHINA},
    {"SHIZA", 12, PACK_SHIZO},
    {"RANDOM_SYMBOLS", 16, PACK_RANSYMBOLS}
};