#include "lvgl/lvgl.h"
#include <windows.h>
#include <time.h>

#if LV_USE_SYSMON && LV_USE_OS == LV_OS_NONE

/**
 * Get system idle percentage
 * Returns a simulated value since getting real idle time on Windows is complex
 * In production, use Performance Counters or other system APIs
 */
uint32_t lv_os_get_idle_percent(void)
{
    /* Simulate idle percentage between 70-95% (CPU usage 5-30%) */
    /* Using time-based pseudo-random for variation */
    static uint32_t counter = 0;
    counter++;
    
    /* Generate a value between 70-95 using simple algorithm */
    uint32_t base = 70;
    uint32_t variation = (counter * 7 + 13) % 26; /* 0-25 range, cycles slowly */
    
    return base + variation; /* Returns 70-95% idle (5-30% CPU usage) */
}

#endif /* LV_USE_SYSMON && LV_USE_OS == LV_OS_NONE */
