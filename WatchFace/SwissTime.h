#ifndef SWISS_TIME_H
#define SWISS_TIME_H

#include <Arduino.h>

// Swiss German time phrase, as words (UTF-8 string literals).
//
//   minutes rounded to 5:  :00  <hour>               :30  halbi <next>
//                          :05  föif ab <hour>       :35  föif ab halbi <next>
//                          :10  zä ab <hour>         :40  zwänzg vor <next>
//                          :15  füfzä ab <hour>      :45  füfzä vor <next>
//                          :20  zwänzg ab <hour>     :50  zä vor <next>
//                          :25  föif vor halbi <next> :55 föif vor <next>
//   deviation from the rounded time:  0 -> "genau ..."   ±1 -> as is
//                                    +2 -> "... gsi"     -2 -> "bald ..."
//
// Writes up to `max` words to `out` and returns how many.
int swissTimeWords(int hour24, int minute, const char *out[], int max);

// Converts UTF-8 (as in the string literals above) to Latin-1 for the GFX fonts made by
// tools/ttf2gfx.py. Characters outside Latin-1 become '?'.
String utf8ToLatin1(const char *s);

#endif
