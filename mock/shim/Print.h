// Subset of Arduino's Print class (what Adafruit_GFX and watch faces use).
#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include "WString.h"

#define DEC 10
#define HEX 16
#define OCT 8
#define BIN 2

class Print {
public:
  virtual ~Print() = default;
  virtual size_t write(uint8_t) = 0;
  virtual size_t write(const uint8_t *buf, size_t n) { size_t k = 0; while (n--) k += write(*buf++); return k; }
  size_t write(const char *s) { return s ? write((const uint8_t *)s, std::strlen(s)) : 0; }
  size_t write(const char *b, size_t n) { return write((const uint8_t *)b, n); }

  size_t print(const __FlashStringHelper *s) { return write(reinterpret_cast<const char *>(s)); }
  size_t print(const String &s) { return write(s.c_str(), s.length()); }
  size_t print(const char *s) { return write(s); }
  size_t print(char c) { return write((uint8_t)c); }
  size_t print(unsigned char v, int base = DEC) { return print(String((unsigned long)v, base)); }
  size_t print(int v, int base = DEC) { return print(String((long)v, base)); }
  size_t print(unsigned int v, int base = DEC) { return print(String((unsigned long)v, base)); }
  size_t print(long v, int base = DEC) { return print(String(v, base)); }
  size_t print(unsigned long v, int base = DEC) { return print(String(v, base)); }
  size_t print(long long v, int base = DEC) { return print(String((long)v, base)); }
  size_t print(unsigned long long v, int base = DEC) { return print(String((unsigned long)v, base)); }
  size_t print(double v, int digits = 2) { return print(String(v, (unsigned char)digits)); }

  size_t println() { return write("\r\n"); }
  template <class T> size_t println(const T &v) { size_t n = print(v); return n + println(); }
  template <class T> size_t println(const T &v, int fmt) { size_t n = print(v, fmt); return n + println(); }

  size_t printf(const char *fmt, ...) __attribute__((format(printf, 2, 3))) {
    char buf[256];
    va_list ap; va_start(ap, fmt); int n = std::vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    return n > 0 ? write(buf, std::min<size_t>(n, sizeof buf - 1)) : 0;
  }
};
