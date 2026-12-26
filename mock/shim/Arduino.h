// Minimal Arduino core shim so Watchy watch faces and Adafruit_GFX compile on desktop.
#pragma once
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cstdio>
#include <algorithm>

#ifndef ARDUINO
#define ARDUINO 10819
#endif
#define PROGMEM
#define PSTR(s) (s)
#ifndef pgm_read_byte
#define pgm_read_byte(addr) (*(const unsigned char *)(addr))
#endif
#ifndef pgm_read_word
#define pgm_read_word(addr) (*(const unsigned short *)(addr))
#endif

#ifndef PI
#define PI 3.1415926535897932384626433832795
#endif
#define HALF_PI 1.5707963267948966192313216916398
#define TWO_PI 6.283185307179586476925286766559
#define DEG_TO_RAD 0.017453292519943295769236907684886
#define RAD_TO_DEG 57.295779513082320876798154814105

inline double radians(double deg) { return deg * DEG_TO_RAD; }
inline double degrees(double rad) { return rad * RAD_TO_DEG; }
template <class T> constexpr T sq(T x) { return x * x; }

typedef uint8_t byte;
typedef bool boolean;

template <class T, class U> constexpr auto min(T a, U b) { return a < b ? a : b; }
template <class T, class U> constexpr auto max(T a, U b) { return a > b ? a : b; }
template <class T, class L, class H> constexpr T constrain(T x, L lo, H hi) {
  return x < lo ? lo : (x > hi ? hi : x);
}
inline long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
inline long random(long howbig) { return howbig ? std::rand() % howbig : 0; }
inline long random(long lo, long hi) { return lo + random(hi - lo); }
inline void randomSeed(unsigned long s) { std::srand(s); }
inline void delay(unsigned long) {}
inline unsigned long millis() { return 0; }
inline void yield() {}

#include "WString.h"
#include "Print.h"
