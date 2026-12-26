// Small subset of Arduino's String class, backed by std::string.
#pragma once
#include <string>
#include <cstdlib>
#include <cstdio>
#include <algorithm>

class __FlashStringHelper;
#define F(s) (reinterpret_cast<const __FlashStringHelper *>(s))

class String {
public:
  String() = default;
  String(const char *s) : s_(s ? s : "") {}
  String(const std::string &s) : s_(s) {}
  String(const __FlashStringHelper *s) : s_(reinterpret_cast<const char *>(s)) {}
  explicit String(char c) : s_(1, c) {}
  String(int v, unsigned char base = 10) : s_(fmtInt(v, base)) {}
  String(unsigned int v, unsigned char base = 10) : s_(fmtUInt(v, base)) {}
  String(long v, unsigned char base = 10) : s_(fmtInt(v, base)) {}
  String(unsigned long v, unsigned char base = 10) : s_(fmtUInt(v, base)) {}
  String(float v, unsigned char decimals = 2) : s_(fmtFloat(v, decimals)) {}
  String(double v, unsigned char decimals = 2) : s_(fmtFloat(v, decimals)) {}

  const char *c_str() const { return s_.c_str(); }
  unsigned int length() const { return s_.size(); }
  char charAt(unsigned int i) const { return i < s_.size() ? s_[i] : 0; }
  char operator[](unsigned int i) const { return charAt(i); }
  String substring(unsigned int from) const { return from < s_.size() ? String(s_.substr(from)) : String(); }
  String substring(unsigned int from, unsigned int to) const {
    if (from > to) std::swap(from, to);
    return from < s_.size() ? String(s_.substr(from, to - from)) : String();
  }
  int indexOf(char c, unsigned int from = 0) const { auto p = s_.find(c, from); return p == std::string::npos ? -1 : (int)p; }
  int indexOf(const String &t, unsigned int from = 0) const { auto p = s_.find(t.s_, from); return p == std::string::npos ? -1 : (int)p; }
  bool startsWith(const String &t) const { return s_.rfind(t.s_, 0) == 0; }
  bool endsWith(const String &t) const { return s_.size() >= t.s_.size() && s_.compare(s_.size() - t.s_.size(), t.s_.size(), t.s_) == 0; }
  void toUpperCase() { std::transform(s_.begin(), s_.end(), s_.begin(), ::toupper); }
  void toLowerCase() { std::transform(s_.begin(), s_.end(), s_.begin(), ::tolower); }
  void trim() { auto b = s_.find_first_not_of(" \t\r\n"); auto e = s_.find_last_not_of(" \t\r\n"); s_ = b == std::string::npos ? "" : s_.substr(b, e - b + 1); }
  void replace(const String &a, const String &b) {
    if (a.s_.empty()) return;
    for (size_t p = 0; (p = s_.find(a.s_, p)) != std::string::npos; p += b.s_.size()) s_.replace(p, a.s_.size(), b.s_);
  }
  long toInt() const { return std::strtol(s_.c_str(), nullptr, 10); }
  float toFloat() const { return std::strtof(s_.c_str(), nullptr); }
  bool equals(const String &o) const { return s_ == o.s_; }

  String &operator+=(const String &o) { s_ += o.s_; return *this; }
  String &operator+=(const char *o) { s_ += o; return *this; }
  String &operator+=(char c) { s_ += c; return *this; }
  String &operator+=(int v) { s_ += fmtInt(v, 10); return *this; }
  friend String operator+(String a, const String &b) { return a += b; }
  friend String operator+(String a, const char *b) { return a += b; }
  friend String operator+(const char *a, const String &b) { return String(a) += b; }
  friend String operator+(String a, char b) { return a += b; }
  friend String operator+(String a, int b) { return a += b; }
  bool operator==(const String &o) const { return s_ == o.s_; }
  bool operator==(const char *o) const { return s_ == o; }
  bool operator!=(const String &o) const { return s_ != o.s_; }
  bool operator<(const String &o) const { return s_ < o.s_; }

private:
  std::string s_;
  static std::string fmtUInt(unsigned long v, unsigned char base) {
    if (base < 2) base = 10;
    std::string r;
    do { int d = v % base; r += char(d < 10 ? '0' + d : 'A' + d - 10); v /= base; } while (v);
    return std::string(r.rbegin(), r.rend());
  }
  static std::string fmtInt(long v, unsigned char base) {
    if (v < 0 && base == 10) return "-" + fmtUInt((unsigned long)(-v), base);
    return fmtUInt((unsigned long)v, base);
  }
  static std::string fmtFloat(double v, unsigned char d) {
    char buf[64]; std::snprintf(buf, sizeof buf, "%.*f", d, v); return buf;
  }
};
