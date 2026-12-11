/* ==================== HardwareConfig_Select.h ==================== */
#pragma once

/* =============== INCLUDES =============== */
#if __has_include("user/HardwareConfig.h")
    #include "user/HardwareConfig.h"
#else
    #include "default/HardwareConfig.h"
#endif