// Bench test sketch of the Slice_PRTO boards, for the steps of docs/testing.md: the
// e-stop input and the status LED. It sets no other pin, so it does nothing to what
// is built on the board.
//
// Serial, 115200 baud, one line per second:
//   D2:1
// D2 is the e-stop input, 0 = stop.
#include <Arduino.h>
#include <avr/wdt.h>
#include <bread_slice_core.h>
#include <bsc_status_led.h>

static const uint8_t ESTOP_PIN = 2;
static const unsigned long PRINT_MS = 1000;

// No internal pull-up, as on every Slice. A stop only shows: there is nothing to
// switch off.
static bsc::EStop estop(ESTOP_PIN, bsc::EStop::NoPullUp);
static bsc::StatusLed statusLed;

void setup()
{
    // The flag of a watchdog reset keeps the watchdog on, at 16 ms, whatever
    // wdt_disable() does. Without a bootloader nothing else clears it.
    MCUSR = 0;
    wdt_disable();
    estop.begin();
    statusLed.begin();
    statusLed.set(bsc::StatusLed::Boot);
    Serial.begin(115200);
    bsc::bootWait(estop, 1000, nullptr);
    wdt_enable(WDTO_1S);
}

void loop()
{
    wdt_reset();
    const unsigned long now = millis();
    estop.poll(now);
    statusLed.set(bsc::StatusLed::stateFor(estop.asserted(), false));

    static unsigned long lastPrint = 0;
    if (now - lastPrint < PRINT_MS)
        return;
    lastPrint = now;
    Serial.print(F("D2:"));
    Serial.println(digitalRead(ESTOP_PIN));
}
