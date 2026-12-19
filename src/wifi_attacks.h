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


static const char* PACK_WAR[27] PROGMEM = {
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
static const char* PACK_CHINA[18] PROGMEM = {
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
static const char* PACK_SHIZO[12] PROGMEM = {
    "☣ ПPOBODNTCЯ O4ИCTKA ☣", "COXPAHЯЙTE☢CПOKOЙCTBNE", "OЧИCTKA⊕P∆DIOЭФИPA",
    "⸸ БOГ BAC HE CПACET ✞", "OHN M0┌YT YCLЫШATb∅",  "AHTEHHЫ ПPNHOCЯT БOЛЬ",
    "🗺 HE OTBEЧAЙTE ИM ⚠", "BOЛHЫ ЭTO ATTPAKTOP 𒅒", "⋢ 3AГЛYШNTE ∅ ШYM Ω",
    "☬ OHИ ИДYT ☬",         "✹ ПЛAHETA ❂ PЯDOM ∓",    "⋢ OHN ⋩ CPEДИ ༆ BAC ℥",
};
static const char* PACK_RANSYMBOLS[16] PROGMEM = {
    "▒ ▒ ▒ ▒ ▒ ▒ ▒ ▒ ▒",             "⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ⎍ ",    "∑ ∑ ∑ ∑ ∑ ∑ ∑ ∑ ∑", "𝄃𝄃𝄂𝄂𝄀𝄁",
    "∰ ∰ ∰ ∰ ∰ ∰ ∰ ∰ ∰", "🖥 🖥 🖥 🖥 🖥",             "🛰 🛰 🛰 🛰 🛰",
    "⛛ ⛛ ⛛ ⛛ ⛛ ⛛ ⛛ ⛛ ⛛",      "⛯ ⛯ ⛯ ⛯ ⛯ ⛯ ⛯ ⛯ ⛯", "⚐ ⚑ ⚐ ⚑ ⚐ ⚑ ⚐ ⚑ ⚐",
    "〄 〄 〄 〄 〄 〄 〄 〄 〄",      "🔘 🔘 🔘 🔘 🔘",         "✇ ✇ ✇ ✇ ✇ ✇ ✇ ✇ ✇",
    "✉ ✉ ✉ ✉ ✉ ✉ ✉ ✉ ✉",      "☬ ☬ ☬ ☬ ☬ ☬ ☬ ☬ ☬",     "⟴ ⟴ ⟴ ⟴ ⟴ ⟴ ⟴ ⟴ ⟴"
};

struct Pack {
    const char* name;
    uint8_t size;
    const char* const* ssids;
};

static const Pack SSID_PACKS[] PROGMEM {
    {"WIFI_WAR", 27, PACK_WAR},
    {"RED SUN IN THE SKY", 18, PACK_CHINA},
    {"SHIZA", 12, PACK_SHIZO},
    {"RANDOM_SYMBOLS", 16, PACK_RANSYMBOLS}
};

#endif