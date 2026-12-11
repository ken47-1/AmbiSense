/* ==================== rtc_manager.h ==================== */
#pragma once

/* =============== INCLUDES =============== */

/* ============ CONFIG ============ */
#include "config/HubConfig_Select.h"
#include "config/HardwareConfig_Select.h"

/* ============ THIRD-PARTY ============ */
#include <RTClib.h>

/* ============ CORE ============ */
#include <Wire.h>

/* =============== TYPES =============== */
/* ============ ENUMS ============ */
enum class SyncState { IDLE, SYNCING, DONE, FAILED };

/* ============ STRUCTS ============ */
struct NTPStatus {
    SyncState state;
    int       retries;
    bool      everSynced;
};

namespace AmbiSense::Hub {

/* =============== API =============== */
class RTCManager {
public:
    RTCManager();

    void begin();
    void update(uint32_t nowMs, bool wifiConnected, const char* ntpServer);

    DateTime  getTime();
    NTPStatus getNTPStatus() const { return _ntpStatus; }
    bool      isRunning()    const { return _running; }

    void forceSync() {
        _syncInProgress       = false;
        _syncStarted          = 0;
        _ntpStatus.everSynced = false;
        _ntpStatus.state      = SyncState::IDLE;
        _ntpStatus.retries    = 0;
    }

private:
    void _startSync(const char* ntpServer);
    void _finishSync();

    RTC_DS3231  _rtc;
    NTPStatus   _ntpStatus;
    bool        _running;
    int         _lastSyncDay;
    uint32_t    _lastSyncCheck;
    uint32_t    _syncStarted;
    bool        _syncInProgress;
    const char* _ntpServer;
};

} // namespace AmbiSense::Hub
