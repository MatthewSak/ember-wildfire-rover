#include <cassert>
#include <initializer_list>
#include "DualServoBench/DriveLogic.h"
int main() {
  using namespace DriveLogic;
  auto c=parse("LEFT 20"); assert(c.kind==MOVE && c.left==20 && c.right==0 && c.durationMs==1000);
  c=parse("RIGHT -20 0.5"); assert(c.kind==MOVE && c.left==0 && c.right==-20 && c.durationMs==500);
  c=parse("DRIVE 20 -20 2"); assert(c.kind==MOVE && c.left==20 && c.right==-20 && c.durationMs==2000);
  assert(parse("DRIVE ARM").kind==ARM); assert(parse("DRIVE STOP").kind==STOP);
  assert(parse("PAN START").kind==NO_MATCH);
  for (const char *bad:{"LEFT 31","LEFT -31","RIGHT nan","LEFT 20foo","RIGHT 20 inf","RIGHT 20 0","DRIVE 20 20 2.1","DRIVE 20","DRIVE ARM now","LEFT 20 1 extra","DRIVE 20 20 nan","LEFT 20 .09"})
    assert(parse(bad).kind==INVALID);
  assert(dutyAt(20,0)==0 && dutyAt(20,250)==51 && dutyAt(-20,500)==-51);
  for (int p=-30;p<=30;++p) for (uint32_t t=0;t<3000;++t) {
    const auto d=dutyAt(p,t); assert(d>=-76 && d<=76); assert(p>=0?d>=0:d<=0);
  }
  Engine e;
  assert(!e.armed && !e.running); assert(!e.start(20,20,1000,0));
  assert(e.arm(0)); assert(e.start(20,-20,1000,100));
  assert(!e.start(-20,20,1000,200)); // no mid-run reversal or queued movement
  e.tick(1099); assert(e.running); e.tick(1100); assert(!e.running && !e.armed && !e.left && !e.right);
  assert(!e.arm(1500)); assert(e.arm(2100));
  e.tick(17100); assert(!e.armed); assert(!e.start(20,20,1000,17101));
  assert(e.arm(20000)); assert(!e.start(31,0,1000,20001)); assert(!e.armed);
  assert(e.arm(30000)); assert(e.start(20,0,2000,30001)); e.stop(30002); assert(!e.running && !e.armed);
  Engine wrap; assert(wrap.arm(0xffffff00u)); assert(wrap.start(20,20,1000,0xffffff10u));
  wrap.tick(0xffffff10u+999u); assert(wrap.running); wrap.tick(0xffffff10u+1000u); assert(!wrap.running);
}
