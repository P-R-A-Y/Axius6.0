#include "AxiusWIFI.h"

BeaconInfo AxiusWIFI::beaconQueue[AxiusWIFI::BEACON_BUFFER_SIZE];
uint8_t AxiusWIFI::queueHead = 0;
uint8_t AxiusWIFI::queueTail = 0;

extern "C" {
  #include "user_interface.h"
  typedef void (*freedom_outside_cb_t)(uint8 status);
  int  wifi_register_send_pkt_freedom_cb(freedom_outside_cb_t cb);
  void wifi_unregister_send_pkt_freedom_cb(void);
  int  wifi_send_pkt_freedom(uint8 *buf, int len, bool sys_seq);
}

void AxiusWIFI::setChannel(uint8_t channel) {
    if (!wifiEnabled) return;
    wifi_set_channel(channel);
};

void AxiusWIFI::sniffCallback(uint8_t* buf, uint16_t len) {
    onFrame(buf, len);
};

void AxiusWIFI::beginFreedomWIFI() {
    if (wifiEnabled) return;

    wifi_fpm_do_wakeup();
    wifi_fpm_close();

    wifi_set_opmode(STATION_MODE);
    wifiEnabled = true;
};

void AxiusWIFI::startSniffing() {
    if (sniffing) return;

    if (!wifiEnabled) beginFreedomWIFI();

    wifi_station_disconnect();
    wifi_promiscuous_enable(false);
    wifi_set_promiscuous_rx_cb(&AxiusWIFI::sniffCallback);
    wifi_promiscuous_enable(true);

    sniffing = true;
};

void AxiusWIFI::stopSniffing() {
    if (!sniffing) return;

    wifi_promiscuous_enable(false);
    wifi_set_promiscuous_rx_cb(nullptr);

    sniffing = false;

    queueHead = 0;
    queueTail = 0;
};

void AxiusWIFI::endWIFI() {
    if (!wifiEnabled) return;

    stopSniffing();

    wifi_station_disconnect();
    wifi_set_opmode(NULL_MODE);

    wifiEnabled = false;

    wifi_fpm_set_sleep_type(MODEM_SLEEP_T);
    //yield();

    wifi_fpm_open();
    //yield();

    wifi_fpm_do_sleep(0xFFFFFFF);
    //delay(10); fuck you arduino
    //os_delay_us(10000); я прост подумал, а внатуре, а нахуя это вообще нужно то?
};

bool AxiusWIFI::sendWifiFrame(uint8_t *buf, int len) {
    return wifi_send_pkt_freedom(buf, len, false) == 0;
};

// АЛАРМ!!! НЕЧИТАБЕЛЬНЫЙ КОД!!!
void AxiusWIFI::onFrame(uint8_t *buf, uint16_t len) {
    if (len != sizeof(SnifferBuf2)) return; //если какойто левый чзх пакет пришел
    SnifferBuf2 *packet = reinterpret_cast<SnifferBuf2*>(buf);
    if (packet->count != 1) return; //Если вместо одного пришло несколько, хз вроди нужна проверка, а вроди ситуация не очень реалистичная
    uint16_t frameLen = packet->frameLen;  //размер фрейма по итогу
    if (frameLen < 36) return;
    uint16_t capturedLen = frameLen > 112 ? 112 : frameLen; //если размер неверный, тупо обрезаем до верного
    uint8_t *frame = packet->frame;



    
    uint16_t fc = frame[0] | (frame[1] << 8);
    uint8_t type = (fc >> 2) & 0x03;
    uint8_t subtype = (fc >> 4) & 0x0F;
    if (type != 0 || subtype != 8) return;// 0-Management 8-Beacon



    BeaconInfo beacon;

    memcpy(beacon.target_mac, frame + 4, 6); //целевой мак 
    memcpy(beacon.ap_mac, frame + 10, 6);    //тот кто высрал этот фрейм

    beacon.rssi = static_cast<int8_t>(packet->rxControl[0]);
    //beacon.channel = wifi_get_channel(); //фу так делать frame[36+2]

    uint16_t offset = 36;
    uint8_t parsecount = 0;

    while (offset + 2 <= capturedLen && parsecount < 4) {
        uint8_t id = frame[offset];
        uint8_t size = frame[offset + 1];

        offset += 2;

        if (offset + size > capturedLen) return;

        if (id == 0) {
            if (size > 32) return;
            memcpy(beacon.ssid, frame + offset, size);
            beacon.ssidLen = size;
            // if (size == 0) КТО ЭТО БЛЯ?
        } else if (id == 3) {
            beacon.channel = frame[offset];
        }

        offset += size;
        parsecount++;
    }

    uint8_t next = (queueHead + 1) % BEACON_BUFFER_SIZE; //я хз зачем этот код было так усложнять, этот бред собаки не я писал
    if (next == queueTail) return; //если не влезает - вычёркиваем
    beaconQueue[queueHead] = beacon;
    queueHead = next;
};

bool AxiusWIFI::beaconQueueIsEmpty() {
    return queueHead == queueTail;
};

bool AxiusWIFI::popBeacon(BeaconInfo &result) {
    if (queueHead == queueTail) return false;
    result = beaconQueue[queueTail];
    queueTail = (queueTail + 1) % BEACON_BUFFER_SIZE; //толи фентаниловый код толи ИИ слоп хз

    return true;
};