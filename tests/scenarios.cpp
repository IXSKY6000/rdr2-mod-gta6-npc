#include "../src/behavior.hpp"
#include "../src/townsfolk.hpp"
#include <cstdio>
#include <cstdlib>
using namespace frontier;

int checks;
#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #test); std::exit(1); } ++checks; } while (0)
struct Scene {
    Settings cfg;
    Input in;
    Memory state;
    unsigned temperament=1;
    Scene() { in.visible=true; in.distance2=9; in.dt=200; }
    Act tick(unsigned flags=0) {
        in.signals=flags;
        return decide(state,in,temperament,cfg);
    }
    int until(Act action,int ticks) {
        for (int j=1;j<=ticks;j++) if (tick()==action) return j*200;
        return -1;
    }
};

int main() {
    CHECK(isResident(0x838F50CE));
    CHECK(!isResident(0x8F361781));
    CHECK(!isResident(0xC4CC5EE6));
    Vec east{0.25f,0,0}, ahead{3,0,0};
    CHECK(following(ahead,east,east,200));
    CHECK(!following(ahead,{0,0,0},east,200));
    CHECK(!following(ahead,east,{-0.2f,0,0},200));
    CHECK(!following({0,3,0},east,east,200));
    CHECK(!following({3,0,4},east,east,200));
    CHECK(!following({-3,0,0},east,east,200));
    CHECK(!following({8,0,0},east,east,200));
    for (unsigned t=0;t<3;t++) {
        Scene s;
        s.temperament=t;
        s.in.tail=true;
        int glance=s.until(Act::Look,25);
        CHECK(glance>0);
        int retreat=s.until(Act::BackOff,30);
        CHECK(retreat>0 && glance+retreat>=4500+int(t)*1500);
        CHECK(s.tick()==Act::None);
    }
    Scene lost;
    lost.in.tail=true;
    CHECK(lost.until(Act::BackOff,10)==-1);
    lost.in.visible=false;
    CHECK(lost.until(Act::Look,40)==-1);
    CHECK(lost.state.tail==0);
    Scene close;
    close.in.crowd=true;
    CHECK(close.until(Act::BackOff,25)>0);
    Scene dispute;
    CHECK(dispute.tick(Insult)==Act::Look);
    for (int j=0;j<7;j++) dispute.tick(Insult);
    CHECK(dispute.state.tension==3);
    dispute.in.speaking=true;
    CHECK(dispute.tick(Insult|SecondInsult)==Act::Look);
    dispute.in.speaking=false;
    CHECK(dispute.until(Act::BackOff,10)>0);
    Scene peace;
    peace.tick(Bump);
    peace.tick(Block);
    CHECK(peace.state.tension==3);
    peace.tick(Greet);
    CHECK(peace.state.tension==1);
    peace.tick(Calm);
    CHECK(peace.state.tension==0);
    CHECK(peace.until(Act::BackOff,40)==-1);
    Scene witness;
    CHECK(witness.tick(WitnessInsult)==Act::Look);
    CHECK(witness.state.tension==0);
    Scene aim;
    aim.in.aim=true;
    CHECK(aim.tick()==Act::None);
    CHECK(aim.tick()==Act::Yield);
    CHECK(aim.until(Act::Yield,5)==-1);
    Scene prolonged=aim;
    CHECK(prolonged.until(Act::Escape,10)>0);
    CHECK(prolonged.until(Act::Escape,40)==-1);
    aim.in.gunshot=true;
    CHECK(aim.tick()==Act::Escape);
    CHECK(aim.tick()==Act::None);
    CHECK(aim.tick(Hit|NearMiss)==Act::Survive);
    CHECK(aim.tick(Hit)==Act::None);
    Scene patient;
    patient.in.aim=true;
    patient.temperament=2;
    CHECK(patient.until(Act::Escape,3)>0);
    Scene unarmed;
    unarmed.cfg.handsUp=false;
    unarmed.in.aim=true;
    CHECK(unarmed.until(Act::Escape,3)>0);
    Scene sound;
    sound.in.visible=false;
    sound.in.gunshot=true;
    sound.in.distance2=625;
    CHECK(sound.tick()==Act::None);
    sound.in.visible=true;
    CHECK(sound.tick()==Act::Look);
    sound.in.visible=false;
    sound.in.distance2=16;
    CHECK(sound.tick()==Act::Escape);
    Scene down;
    down.in.busy=true;
    CHECK(down.tick(Hit)==Act::None);
    down.in.busy=false;
    CHECK(down.tick()==Act::Survive);
    Scene severe;
    severe.in.busy=true;
    severe.tick(Hit);
    CHECK(severe.until(Act::Survive,20)==-1);
    severe.in.busy=false;
    CHECK(severe.tick()==Act::None);
    Scene miss;
    CHECK(miss.tick(NearMiss)==Act::Escape);
    std::printf("%d checks passed\n",checks);
}
