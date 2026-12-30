#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

namespace Bench {
constexpr int neutralUs=1500, peakUs=1600;
constexpr uint32_t minLegMs=500, maxLegMs=20000;
enum Kind { INVALID, HELP, STATUS, TIME, START, STOP };
struct Command { Kind kind; int servo; uint32_t legMs; };

inline bool seconds(const char *s,uint32_t &ms) {
  if (!s || !*s) return false;
  char *end=nullptr;
  const double value=strtod(s,&end);
  if (end==s || !isfinite(value)) return false;
  while (*end==' ') ++end;
  if (*end || value<.5 || value>20.) return false;
  ms=static_cast<uint32_t>(value*1000.+.5);
  return ms>=minLegMs && ms<=maxLegMs;
}

inline Command parse(const char *s) {
  if (!strcmp(s,"HELP")) return {HELP,-1,0};
  if (!strcmp(s,"STATUS")) return {STATUS,-1,0};
  if (!strcmp(s,"STOP") || !strcmp(s,"OFF")) return {STOP,-1,0};
  if (!strcmp(s,"START")) return {START,0,0}; // legacy: PAN only
  int index=-1;
  if (!strncmp(s,"PAN ",4)) { index=0; s+=4; }
  else if (!strncmp(s,"LIFT ",5)) { index=1; s+=5; }
  else return {INVALID,-1,0};
  if (!strcmp(s,"START")) return {START,index,0};
  if (!strcmp(s,"STOP") || !strcmp(s,"OFF")) return {STOP,index,0};
  uint32_t ms=0;
  if (!strncmp(s,"TIME ",5) && seconds(s+5,ms)) return {TIME,index,ms};
  return {INVALID,-1,0};
}

inline int pulse(uint32_t elapsedMs,uint32_t legMs) {
  if (legMs<minLegMs || legMs>maxLegMs) return neutralUs;
  if (elapsedMs<=legMs)
    return neutralUs+static_cast<int>((elapsedMs*(peakUs-neutralUs))/legMs);
  if (elapsedMs<2*legMs)
    return peakUs-static_cast<int>(((elapsedMs-legMs)*(peakUs-neutralUs))/legMs);
  return neutralUs;
}
}
