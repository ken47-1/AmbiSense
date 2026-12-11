/* ==================== network.h ==================== */
#pragma once

/* =============== INCLUDES =============== */

/* ============ CONFIG ============ */
#include "config/HubConfig_Select.h"
#include "config/PacketProtocol.h"

/* ============ PROJECT ============ */
#include "log/log.h"
#include "sensors/sensors.h"
#include "time/rtc_manager.h"
#include "services/weather/weather.h"
#include "services/location/location_resolver.h"

/* ============ CORE ============ */
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Preferences.h>

namespace AmbiSense::Hub {

/* =============== TYPES =============== */
/* ============ CALLBACKS ============ */
using OnConfigReceived = void(*)(const ConfigPacket&);
using OnCmdReceived    = void(*)(const CmdPacket&);

/* =============== API =============== */
class Network {
/* ============ PUBLIC ============ */
public:
    Network();

    /* ========= LIFECYCLE ========= */
    void begin();
    void update();

    /* ========= ACTIONS ========= */
    void broadcastData(const DataPacket& pkt);
    void sendAck(const uint8_t* mac, uint8_t ackSeq);
    void connectWiFi();

    /* ========= STORAGE ========= */
    bool loadConfig();
    void saveConfig(const ConfigPacket& pkt);

    /* ========= CALLBACKS ========= */
    void setOnConfigReceived(OnConfigReceived cb) { _onConfig = cb; }
    void setOnCmdReceived(OnCmdReceived       cb) { _onCmd    = cb; }

    /* ========= MODULE WIRING ========= */
    void attachModules(Sensors* sensors, RTCManager* rtc);

    /* ========= GETTERS ========= */
    bool        isConnected()  const { return WiFi.status() == WL_CONNECTED; }
    bool        hasConfig()    const { return _hasConfig; }
    const char* getSSID()      const { return _ssid; }
    const char* getPassword()  const { return _password; }
    const char* getNTPServer() const { return _ntpServer; }

    /* ========= ESP-NOW INTERNALS ========= */
    static void     _onDataRecv(const uint8_t* mac, const uint8_t* data, int len);
    static Network* _instance;

/* ============ PRIVATE ============ */
private:
    /* ========= HANDLERS ========= */
    void _handleReceived(const uint8_t* mac, const uint8_t* data, int len);
    void _learnDisplayMac(const uint8_t* mac);
    void _buildDataPacket(DataPacket& pkt, const WeatherData& w);

    /* ========= STATE ========= */
    /* ------ Module references ------ */
    Sensors*         _sensors;
    RTCManager*      _rtc;
    Weather          _weather;
    LocationResolver _locationResolver;

    /* ------ Flash ------ */
    Preferences _prefs;

    /* ------ Config ------ */
    char     _ssid[33];
    char    _password[64];
    char    _ntpServer[64];
    bool    _hasConfig;
    uint8_t _displayMac[6];
    bool    _hasDisplayMac;

    /* ------ Broadcast ------ */
    uint32_t _now;
    uint8_t  _seqCounter;
    uint32_t _lastBroadcastMs;
    uint32_t _lastReconnectAttempt;

    /* ------ Wi-Fi State Machine ------ */
    enum class WifiState { IDLE, CONNECTING, CONNECTED, WAIT_RETRY };
    WifiState _wifiState = WifiState::IDLE;
    uint32_t  _connectTimeoutMs = 0;

    /* ------ Callbacks ------ */
    OnConfigReceived _onConfig;
    OnCmdReceived    _onCmd;
};

} // namespace AmbiSense::Hub
