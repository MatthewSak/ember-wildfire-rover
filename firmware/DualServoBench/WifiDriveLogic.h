#pragma once
#include <stdint.h>
namespace WifiDrive {
constexpr uint32_t leaseMs=500, idleArmMs=15000;
inline int dutyAt(int pct,uint32_t elapsed) {
  if(pct < -100 || pct > 100)return 0;
  const int target=(pct<0?-pct:pct)*255/100;
  const int d=target*(elapsed<250?elapsed:250)/250;
  return pct<0?-d:d;
}
struct State {
  bool armed=false, running=false;
  uint32_t token=0, sequence=0, armedAt=0, startedAt=0, heartbeatAt=0;
  int direction=0,power=20;
  void stop() { armed=running=false; token=0; direction=0; }
  void tick(uint32_t now) {
    if ((running && uint32_t(now-heartbeatAt)>=leaseMs) ||
        (armed && !running && uint32_t(now-armedAt)>=idleArmMs)) stop();
  }
  bool arm(uint32_t key,uint32_t now,int selectedPower=30) {
    tick(now); if (armed || !key || selectedPower<0 || selectedPower>100) return false;
    power=selectedPower;token=key; sequence=0; armed=true; running=false; armedAt=now; return true;
  }
  bool move(uint32_t key,uint32_t seq,int dir,uint32_t now) {
    tick(now);
    if (!armed || key!=token || seq<=sequence || dir<1 || dir>4) return false;
    if (running && direction!=dir) { stop(); return false; }
    sequence=seq; heartbeatAt=now;
    if (!running) { startedAt=now; direction=dir; running=true; }
    return true;
  }
  void targets(int &left,int &right) const {
    left=right=0; if (!running) return;
    // Installed wheel polarity reported by user: left+ forward, right- forward.
    if (direction==1) { left=power; right=-power; }
    if (direction==2) { left=-power; right=power; }
    if (direction==3) { left=-power; right=-power; }
    if (direction==4) { left=power; right=power; }
  }
};
}
