// Host stand-in: records what the firmware does with the watchdog, and when. The
// reset flags start with WDRF set, as after a watchdog reset: until it is cleared
// the watchdog cannot be turned off.
#pragma once
#include <Arduino.h>
#define WDTO_1S 6
inline uint8_t MCUSR = 0x08;
inline bool hostWdtOn = false;
inline bool hostWdtWentOff = false;
inline bool hostWdtOffFirst = false; // before the pins and Serial were set up
inline int hostWdtTimeout = -1;
inline unsigned long hostWdtOnMs = 0; // when it was enabled
inline int hostWdtResets = 0;
inline void wdt_disable()
{
    hostWdtOn = MCUSR & 0x08;
    hostWdtWentOff = !hostWdtOn;
    hostWdtOffFirst = Serial.baud == 0;
    for (int mode : hostMode)
        hostWdtOffFirst = hostWdtOffFirst && mode == -1;
}
inline void wdt_enable(int timeout)
{
    hostWdtOn = true;
    hostWdtTimeout = timeout;
    hostWdtOnMs = hostMs;
}
inline void wdt_reset() { hostWdtResets++; }
