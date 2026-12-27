// The firmware on a model of the board's pins.
#include <Arduino.h>
#include "check.h"
#include "../../src/main.cpp"

static bool led(int r, int g, int b)
{
    const uint8_t *f = bsc_host_led_frame; // green, red, blue
    return f[0] == g && f[1] == r && f[2] == b;
}
static std::string run(int ms)
{
    Serial.out.clear();
    while (ms--)
    {
        hostMs++;
        loop();
    }
    return Serial.out;
}

int main()
{
    // Power-up with bus pin 6 open: a stop.
    static bool blue = true; // all through the boot wait
    hostOnRead = [] { blue = blue && led(0, 0, 50); };
    hostMsStep = 1;
    setup();
    hostMsStep = 0;
    hostOnRead = nullptr;
    CHECK(blue);
    CHECK(Serial.baud == 115200);
    CHECK(led(0, 0, 50));
    CHECK(hostMs >= 1000);
    CHECK(estop.asserted()); // the boot wait sampled the line

    // The watchdog went off before anything else, and came on after the wait.
    CHECK(hostWdtWentOff && hostWdtOffFirst);
    CHECK(hostWdtOn && hostWdtTimeout == WDTO_1S);
    CHECK(hostWdtOnMs >= 1000);

    // D2 is an input without a pull-up, and no other pin is set. The LED's D5 is
    // set in its own header.
    for (int p = 0; p < 22; p++)
        CHECK(hostMode[p] == (p == 2 ? INPUT : -1));

    // One line a second, also in a stop.
    run(1000);
    hostWdtResets = 0;
    CHECK(run(1000) == "D2:0\r\n");
    CHECK(hostWdtResets == 1000); // every pass
    CHECK(run(3000) == "D2:0\r\nD2:0\r\nD2:0\r\n");
    CHECK(led(50, 0, 0));

    // Released: green once the line has been high for the debounce time.
    hostLevel[2] = HIGH;
    run(20);
    CHECK(led(50, 0, 0));
    run(20);
    CHECK(led(0, 25, 0));
    CHECK(run(1000) == "D2:1\r\n");

    // Pressed: red in the same pass.
    hostLevel[2] = LOW;
    run(1);
    CHECK(led(50, 0, 0));
    CHECK(run(1000) == "D2:0\r\n");

    CHECK(hostWrites == 0);
    return checkReport("test_firmware");
}
