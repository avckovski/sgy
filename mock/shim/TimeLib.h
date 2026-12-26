// Subset of the Arduino Time library (TimeLib.h) used by Watchy.
#pragma once
#include <cstdint>
#include <ctime>

typedef struct {
  uint8_t Second;
  uint8_t Minute;
  uint8_t Hour;
  uint8_t Wday; // day of week, Sunday is day 1
  uint8_t Day;
  uint8_t Month;
  uint8_t Year; // offset from 1970
} tmElements_t;

#define tmYearToCalendar(Y) ((Y) + 1970)
#define CalendarYrToTm(Y) ((Y) - 1970)
#define tmYearToY2k(Y) ((Y) - 30)
#define y2kYearToTm(Y) ((Y) + 30)

#define SECS_PER_MIN ((time_t)(60UL))
#define SECS_PER_HOUR ((time_t)(3600UL))
#define SECS_PER_DAY ((time_t)(SECS_PER_HOUR * 24UL))

inline const char *dayStr(uint8_t d) {
  static const char *n[] = {"Err", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  return n[d <= 7 ? d : 0];
}
inline const char *dayShortStr(uint8_t d) {
  static const char *n[] = {"Err", "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
  return n[d <= 7 ? d : 0];
}
inline const char *monthStr(uint8_t m) {
  static const char *n[] = {"", "January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December"};
  return n[m <= 12 ? m : 0];
}
inline const char *monthShortStr(uint8_t m) {
  static const char *n[] = {"Err", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  return n[m <= 12 ? m : 0];
}

inline time_t makeTime(const tmElements_t &t) {
  struct tm tm = {};
  tm.tm_sec = t.Second; tm.tm_min = t.Minute; tm.tm_hour = t.Hour;
  tm.tm_mday = t.Day; tm.tm_mon = t.Month - 1; tm.tm_year = tmYearToCalendar(t.Year) - 1900;
  return timegm(&tm);
}
inline void breakTime(time_t ts, tmElements_t &t) {
  struct tm tm;
  gmtime_r(&ts, &tm);
  t.Second = tm.tm_sec; t.Minute = tm.tm_min; t.Hour = tm.tm_hour;
  t.Wday = tm.tm_wday + 1; t.Day = tm.tm_mday; t.Month = tm.tm_mon + 1;
  t.Year = CalendarYrToTm(tm.tm_year + 1900);
}
