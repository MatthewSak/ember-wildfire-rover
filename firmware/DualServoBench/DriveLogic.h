#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

namespace DriveLogic {
constexpr uint32_t armWindowMs=15000, cooldownMs=1000;
constexpr int maxPercent=30;
enum Kind { NO_MATCH, INVALID, ARM, STOP, MOVE };
struct Command { Kind kind; int left; int right; uint32_t durationMs; };

inline bool percent(const char *s,int &value) {
  if (!s || !*s) return false;
  char *end=nullptr;
  const long n=strtol(s,&end,10);
  if (end==s || *end || n < -maxPercent || n > maxPercent) return false;
  value=static_cast<int>(n); return true;
}

inline bool duration(const char *s,uint32_t &ms) {
  if (!s || !*s) return false;
  char *end=nullptr;
  const double n=strtod(s,&end);
  if (end==s || *end || !isfinite(n) || n<.1 || n>2.) return false;
  ms=static_cast<uint32_t>(n*1000.+.5); return true;
}

inline Command parse(const char *input) {
  char copy[80];
  if (strlen(input)>=sizeof(copy)) return {INVALID,0,0,0};
  strcpy(copy,input);
  char *save=nullptr,*tokens[6]; int count=0;
  for (char *p=strtok_r(copy," ",&save);p;p=strtok_r(nullptr," ",&save)) {
    if (count==6) return {INVALID,0,0,0};
    tokens[count++]=p;
  }
  if (!count) return {NO_MATCH,0,0,0};
  const bool drive=!strcmp(tokens[0],"DRIVE"), left=!strcmp(tokens[0],"LEFT"), right=!strcmp(tokens[0],"RIGHT");
  if (!drive && !left && !right) return {NO_MATCH,0,0,0};
  if (drive && count==2 && !strcmp(tokens[1],"ARM")) return {ARM,0,0,0};
  if (drive && count==2 && (!strcmp(tokens[1],"STOP") || !strcmp(tokens[1],"OFF"))) return {STOP,0,0,0};
  int l=0,r=0; uint32_t ms=1000;
  if (drive && (count==3 || count==4) && percent(tokens[1],l) && percent(tokens[2],r)
      && (count==3 || duration(tokens[3],ms))) return {MOVE,l,r,ms};
  int p=0;
  if ((left || right) && (count==2 || count==3) && percent(tokens[1],p)
      && (count==2 || duration(tokens[2],ms))) return {MOVE,left?p:0,right?p:0,ms};
  return {INVALID,0,0,0};
}

inline int dutyAt(int pct,uint32_t elapsedMs) {
  if (pct < -maxPercent || pct > maxPercent) return 0;
  const int magnitude=pct<0?-pct:pct;
  const int target=magnitude*255/100;
  const uint32_t ramp=elapsedMs<250?elapsedMs:250;
  const int duty=static_cast<int>(target*ramp/250);
  return pct<0?-duty:duty;
}

struct Engine {
  bool armed=false,running=false,hasStopped=false;
  int left=0,right=0;
  uint32_t armedAt=0,startedAt=0,durationMs=0,stoppedAt=0;
  void stop(uint32_t now) {
    if (running) { stoppedAt=now; hasStopped=true; }
    armed=running=false; left=right=0; durationMs=0;
  }
  bool arm(uint32_t now) {
    if (running || (hasStopped && static_cast<uint32_t>(now-stoppedAt)<cooldownMs)) return false;
    armed=true; armedAt=now; return true;
  }
  bool start(int l,int r,uint32_t ms,uint32_t now) {
    if (!armed || running) return false;
    if (static_cast<uint32_t>(now-armedAt)>=armWindowMs) { stop(now); return false; }
    if (l < -maxPercent || l > maxPercent || r < -maxPercent || r > maxPercent || ms<100 || ms>2000) {
      stop(now); return false;
    }
    armed=false; running=true; left=l; right=r; durationMs=ms; startedAt=now; return true;
  }
  void tick(uint32_t now) {
    if ((running && static_cast<uint32_t>(now-startedAt)>=durationMs)
        || (armed && static_cast<uint32_t>(now-armedAt)>=armWindowMs)) stop(now);
  }
};
}
