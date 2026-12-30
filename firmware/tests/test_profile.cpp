#include <cassert>
#include <initializer_list>
#include "DualServoBench/BenchProfile.h"
int main() {
  for (uint32_t leg:{500u,1000u,2000u,5000u,20000u}) {
    assert(Bench::pulse(0,leg)==1500);
    assert(Bench::pulse(leg,leg)==1600);
    assert(Bench::pulse(2*leg,leg)==1500);
    for (uint32_t t=1;t<=2*leg+100;++t) {
      const auto p=Bench::pulse(t,leg);
      assert(p>=1500 && p<=1600);
      assert(t<=leg ? p>=Bench::pulse(t-1,leg) : p<=Bench::pulse(t-1,leg));
    }
  }
  auto c=Bench::parse("PAN TIME 2"); assert(c.kind==Bench::TIME && c.servo==0 && c.legMs==2000);
  c=Bench::parse("LIFT TIME 0.5"); assert(c.kind==Bench::TIME && c.servo==1 && c.legMs==500);
  c=Bench::parse("LIFT TIME 20"); assert(c.kind==Bench::TIME && c.legMs==20000);
  c=Bench::parse("PAN START"); assert(c.kind==Bench::START && c.servo==0);
  c=Bench::parse("LIFT START"); assert(c.kind==Bench::START && c.servo==1);
  c=Bench::parse("START"); assert(c.kind==Bench::START && c.servo==0);
  c=Bench::parse("STOP"); assert(c.kind==Bench::STOP && c.servo==-1);
  c=Bench::parse("LIFT STOP"); assert(c.kind==Bench::STOP && c.servo==1);
  for (const char *bad:{"PAN TIME nan","PAN TIME inf","PAN TIME 0","PAN TIME -1","PAN TIME 20.1","PAN TIME 0.49","PAN TIME 2junk","PAN TIME ","LIFT START NOW","PANN START","LIFT TIME 1 2"})
    assert(Bench::parse(bad).kind==Bench::INVALID);
}
