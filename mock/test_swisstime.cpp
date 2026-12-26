// Prints the Swiss German phrase for every minute (or checks known cases with --check).
#include "SwissTime.h"
#include <cstdio>
#include <cstring>
#include <string>

static std::string phrase(int h, int m) {
  const char *w[8];
  int n = swissTimeWords(h, m, w, 8);
  std::string s;
  for (int i = 0; i < n; i++) s += (i ? " " : "") + std::string(w[i]);
  return s;
}

int main(int argc, char **argv) {
  if (argc > 1 && !std::strcmp(argv[1], "--check")) {
    struct { int h, m; const char *want; } cases[] = {
        {3, 0, "genau drü"},          {3, 1, "drü"},
        {3, 2, "drü gsi"},            {3, 3, "bald föif ab drü"},
        {3, 5, "genau föif ab drü"},  {3, 10, "genau zä ab drü"},
        {3, 15, "genau füfzä ab drü"}, {3, 20, "genau zwänzg ab drü"},
        {3, 25, "genau föif vor halbi vieri"}, {3, 30, "genau halbi vieri"},
        {3, 35, "genau föif ab halbi vieri"},  {3, 40, "genau zwänzg vor vieri"},
        {3, 45, "genau füfzä vor vieri"}, {3, 50, "genau zä vor vieri"},
        {3, 55, "genau föif vor vieri"},  {3, 58, "bald vieri"},
        {3, 59, "vieri"},             {0, 0, "genau zwölfi"},
        {12, 30, "genau halbi eis"},  {23, 58, "bald zwölfi"},
        {11, 44, "füfzä vor zwölfi"}, {13, 37, "föif ab halbi zwei gsi"},
    };
    int fail = 0;
    for (auto &c : cases) {
      std::string got = phrase(c.h, c.m);
      if (got != c.want) { std::printf("FAIL %02d:%02d: got '%s', want '%s'\n", c.h, c.m, got.c_str(), c.want); fail++; }
    }
    std::printf("%s (%zu cases)\n", fail ? "FAILED" : "ok", sizeof cases / sizeof *cases);
    return fail != 0;
  }
  for (int h = 0; h < 24; h++)
    for (int m = 0; m < 60; m++) std::printf("%02d:%02d  %s\n", h, m, phrase(h, m).c_str());
}
