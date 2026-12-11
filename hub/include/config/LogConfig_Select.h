/* ==================== LogConfig_Select.h ==================== */
#pragma once

/* =============== INCLUDES =============== */
#if __has_include("user/LogConfig.h")
    #include "user/LogConfig.h"
#else
    #include "default/LogConfig.h"
#endif