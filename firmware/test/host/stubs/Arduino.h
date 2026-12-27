// Host stand-in for the Arduino core: the calls the firmware makes, no more.
// A test sets the pins and the clock and reads what the firmware printed.
#pragma once
#include <stdint.h>
#include <string>

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2

// millis() returns hostMs and then adds hostMsStep, so a wait loop can end.
inline unsigned long hostMs = 0;
inline unsigned long hostMsStep = 0;
inline int hostLevel[22];   // what digitalRead sees
inline int hostWrites = 0;  // calls of digitalWrite: it could switch a pull-up on
// The last pinMode, -1 before the first.
inline int hostMode[22] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
                           -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

inline unsigned long millis() { const unsigned long t = hostMs; hostMs += hostMsStep; return t; }
inline void pinMode(uint8_t pin, uint8_t mode) { hostMode[pin] = mode; }
inline void (*hostOnRead)() = nullptr;
inline int digitalRead(uint8_t pin) { if (hostOnRead) hostOnRead(); return hostLevel[pin]; }
inline void digitalWrite(uint8_t, uint8_t) { hostWrites++; }

#define F(s) (s)

class HardwareSerial
{
public:
    std::string out;
    unsigned long baud = 0;
    void begin(unsigned long b) { baud = b; }
    void print(const char *s) { out += s; }
    void print(int v) { out += std::to_string(v); }
    void println(int v) { print(v); out += "\r\n"; }
};
inline HardwareSerial Serial;
