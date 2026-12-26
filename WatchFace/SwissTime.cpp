#include "SwissTime.h"

namespace {
const char *const HOURS[12] = {"zwölfi", "eis", "zwei", "drü", "vieri", "föifi",
                               "sächsi", "sibni", "achti", "nüni", "zäni", "elfi"};
// index = minutes / 5, for 5..20
const char *const MINUTES[5] = {"", "föif", "zä", "füfzä", "zwänzg"};
} // namespace

int swissTimeWords(int hour24, int minute, const char *out[], int max) {
  int n = 0;
  auto add = [&](const char *w) {
    if (n < max) out[n++] = w;
  };

  int rounded = (minute + 2) / 5 * 5; // 0..60
  int deviation = minute - rounded;  // -2..+2
  int hour = hour24 % 12;
  if (rounded == 60) {
    rounded = 0;
    hour = (hour + 1) % 12;
  }
  const char *cur = HOURS[hour];
  const char *next = HOURS[(hour + 1) % 12];

  if (deviation == 0) add("genau");
  if (deviation == -2) add("bald");

  if (rounded == 0) {
    add(cur);
  } else if (rounded <= 20) {
    add(MINUTES[rounded / 5]);
    add("ab");
    add(cur);
  } else if (rounded == 25) {
    add("föif");
    add("vor");
    add("halbi");
    add(next);
  } else if (rounded == 30) {
    add("halbi");
    add(next);
  } else if (rounded == 35) {
    add("föif");
    add("ab");
    add("halbi");
    add(next);
  } else {
    add(MINUTES[(60 - rounded) / 5]);
    add("vor");
    add(next);
  }

  if (deviation == 2) add("gsi");
  return n;
}

String utf8ToLatin1(const char *s) {
  String r;
  for (const unsigned char *p = (const unsigned char *)s; *p;) {
    if (*p < 0x80) {
      r += (char)*p++;
    } else if ((*p & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) {
      unsigned cp = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);
      r += cp <= 0xFF ? (char)cp : '?';
      p += 2;
    } else {
      r += '?';
      p++;
      while ((*p & 0xC0) == 0x80) p++; // skip rest of a longer sequence
    }
  }
  return r;
}
