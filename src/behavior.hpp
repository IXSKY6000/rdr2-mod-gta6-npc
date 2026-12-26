#pragma once

namespace frontier {
using Ms = unsigned;
struct Vec {
    float x, y, z;
    Vec operator-(Vec b) const { return {x-b.x,y-b.y,z-b.z}; }
    float dot(Vec b) const { return x*b.x+y*b.y; }
    float planar2() const { return dot(*this); }
    float length2() const { return planar2()+z*z; }
};

inline bool following(Vec gap, Vec playerStep, Vec pedStep, Ms dt) {
    // gap points from player to pedestrian. Use actual motion, not camera yaw.
    float minStep = 0.00045f*dt, maxStep = 0.0045f*dt;
    float a=playerStep.planar2(), b=pedStep.planar2(), d=gap.planar2();
    if (gap.z*gap.z>4 || d<2.25f || d>49 || a<minStep*minStep ||
        b<minStep*minStep || a>maxStep*maxStep || b>maxStep*maxStep) return false;
    float parallel=playerStep.dot(pedStep), behind=pedStep.dot(gap);
    return parallel>0 && parallel*parallel>0.72f*a*b &&
           behind>0 && behind*behind>0.65f*b*d;
}

enum Signal : unsigned {
    Greet=1, Insult=2, Bump=4, Calm=8, NearMiss=16, Hit=32,
    Stare=64, Block=128, WitnessInsult=256, SecondInsult=512, ThirdInsult=1024
};
enum class Act { None, Look, BackOff, Yield, Escape, Survive };
struct Input {
    Ms dt=0;
    float distance2=0;
    unsigned signals=0;
    bool visible=false, tail=false, crowd=false, aim=false, gunshot=false;
    bool speaking=false, busy=false;
};
struct Settings {
    Ms followMs=6000;
    Ms spaceMs=3500;
    unsigned radius=30;
    bool enabled=true, showHUD=true, externalDamage=false, pdoLoaded=false;
    bool handsUp=true;
    Ms legDownMs=15000, chatIntervalMs=6000;
    bool painVoices=true, reactions=true, conversations=true;
};
struct Memory {
    unsigned previous=0;
    Ms tail=0, space=0, aim=0, cooldown=0, quiet=0, alarm=0, grace=0, fear=0;
    int tension=0;
    bool yielded=false, wounded=false, warned=false, fled=false;
};

inline Ms decay(Ms value, Ms dt) { return value>dt ? value-dt : 0; }
inline Ms accumulate(Ms value, bool active, Ms dt) {
    return active ? (value<60000 ? value+dt : value) : decay(value,dt*3);
}

// temperament 0 = wary, 1 = ordinary, 2 = patient
inline Act decide(Memory& m, const Input& i, unsigned temperament, const Settings& cfg) {
    unsigned edge=i.signals & ~m.previous;
    m.previous=i.signals;
    m.cooldown=decay(m.cooldown,i.dt);
    m.alarm=decay(m.alarm,i.dt);
    m.grace=decay(m.grace,i.dt);
    m.fear=decay(m.fear,i.dt);
    if (!m.alarm) m.wounded=false;
    m.aim=i.aim && i.visible ? m.aim+i.dt : 0;
    if (!m.aim) m.yielded=m.fled=false;
    if (edge & (Hit|NearMiss)) {
        m.wounded |= (edge&Hit)!=0;
        m.alarm=2400;
        m.cooldown=0;
    }
    if (i.busy) {
        m.tail=m.space=m.aim=0;
        m.warned=false;
        return Act::None;
    }
    auto react=[&](Act a,Ms wait) { m.cooldown=wait; return a; };
    if (m.alarm) {
        m.alarm=0;
        m.fear=6500; m.fled=true;
        m.tension=6;
        return react(m.wounded ? Act::Survive : Act::Escape,6500);
    }
    if (i.gunshot && !m.fear) {
        float range=18.f-4.f*temperament;
        if (i.distance2<=range*range || (i.visible && i.distance2<484)) {
            m.tension=5;
            m.fear=6000; m.fled=true;
            return react(Act::Escape,6000);
        }
        if (i.visible && !m.cooldown) return react(Act::Look,1500);
    }
    if (m.aim>=400 && !m.yielded && !m.fear) {
        m.yielded=true;
        m.tension=6;
        if (cfg.handsUp && temperament!=2 && i.distance2<=144)
            return react(Act::Yield,3000);
        m.fear=6000; m.fled=true;
        return react(Act::Escape,6000);
    }
    if (m.aim>=3000 && m.yielded && !m.fled && !m.fear) {
        m.fear=6000; m.fled=true;
        return react(Act::Escape,6000);
    }
    if (m.aim) return Act::None;

    bool friendly=edge&(Greet|Calm);
    unsigned hostile=edge&(Insult|SecondInsult|ThirdInsult|Bump|Block|Stare);
    if (hostile) {
        m.tension+=(edge&(Insult|SecondInsult|ThirdInsult)) ? 3 : (edge&Bump) ? 2 : 1;
        if (m.tension>9) m.tension=9;
        m.grace=0;
        m.quiet=0;
    } else if (friendly) {
        m.tension=(edge&Calm) || m.tension<2 ? 0 : m.tension-2;
        m.tail=m.space=0;
        m.grace=2500;
    } else if ((m.quiet+=i.dt)>=6000) {
        if (m.tension>0) --m.tension;
        m.quiet=0;
    }
    m.tail=accumulate(m.tail,i.visible && i.tail && !m.grace,i.dt);
    m.space=accumulate(m.space,i.visible && i.crowd && !m.grace && !i.speaking,i.dt);
    if (!m.tail && !m.space) m.warned=false;
    if (!i.visible || m.cooldown || (m.grace>0 && !friendly)) return Act::None;

    Ms limit=cfg.followMs*(75+25*temperament)/100;
    bool pressured=m.tail>=limit || m.space>=cfg.spaceMs;
    if (!i.speaking && (pressured || m.tension>=int(4+temperament))) {
        m.tail=m.space=0;
        m.warned=false;
        m.tension=2;
        return react(Act::BackOff,4400);
    }
    bool glance=!m.warned && (m.tail>=limit/2 || m.space>=cfg.spaceMs/2);
    if (glance) m.warned=true;
    if (hostile || friendly || glance || (edge&WitnessInsult))
        return react(Act::Look,glance ? 1300 : 900);
    return Act::None;
}
}
