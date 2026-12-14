#ifndef AXIUSWIFI
#define AXIUSWIFI

#include <stdint.h>

struct BeaconInfo {
    uint8_t ap_mac[6];
    uint8_t target_mac[6];
    uint8_t channel;
    int8_t  rssi;
    char    ssid[33];
    uint8_t ssidLen;
};

struct SnifferBuf2 {
    uint8_t rxControl[12];
    uint8_t frame[112];
    uint16_t count;
    uint16_t frameLen;
};

class AxiusWIFI {
    public:
        void startSniffing();
        void stopSniffing();
        void beginFreedomWIFI();
        void endWIFI();
        void setChannel(uint8_t channel);
        bool beaconQueueIsEmpty();
        bool popBeacon(BeaconInfo &result);
        bool sendWifiFrame(uint8_t *buf, int len);

        //FABACABA - old prefix
        //DECADE03 - new
        const uint8_t prefix[6] = {0xDE, 0xCA, 0xDE, 0x03, 0x00, 0x00};
    private:
        static void sniffCallback(uint8_t* buf, uint16_t len);
        static void onFrame(uint8_t* buf, uint16_t len);
        const static uint8_t BEACON_BUFFER_SIZE = 32;
        static BeaconInfo beaconQueue[BEACON_BUFFER_SIZE];
        static uint8_t queueHead;
        static uint8_t queueTail;
        bool wifiEnabled = true;
        bool sniffing = false;
};

#endif