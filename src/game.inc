// Game loop shared with the simulated Script Hook host.
struct Track {
    int id;
    unsigned model;
    Ms seen;
    Vec pos;
    Memory state;
    Resident resident;
};
Track tracks[192]{};
Vec lastPlayer{};
int lastHero=0;
Ms lastTick=0;
bool shot=false;

#include "voices.inc"

void reset() {
    if (lastHero) for (auto& t:tracks) t={};
    conversation={};
    chatWait=3000;
    voiceWait=danger=0;
    lastHero=0;
    shot=false;
}

// Stored IDs are only keys. All native calls use current-frame handles.
Track& track(int p,unsigned model,Ms now) {
    Track* oldest=&tracks[0];
    for (auto& t:tracks) {
        if (t.id==p && t.model==model && now-t.seen<=12000) return t;
        if (!t.id || now-t.seen>now-oldest->seen) oldest=&t;
    }
    *oldest={p,model,now,{},{},{}};
    return *oldest;
}

unsigned observe(int p,int player,bool social) {
    auto recent=[&](int flag) {
        return GET_PED_HAS_INTERACTED_WITH_PLAYER(p,player,flag,650);
    };
    unsigned bits=0;
    if (recent(4)) bits|=Hit;
    if (recent(2)) bits|=NearMiss;
    if (social) {
        if (recent(54) || GET_IS_PED_RESPONDING_TO_POSITIVE_INTERACTION(p,player)) bits|=Greet;
        if (recent(32) || GET_IS_PED_RESPONDING_TO_NEGATIVE_INTERACTION(p,player)) bits|=Insult;
        if (recent(62)) bits|=SecondInsult;
        if (recent(63)) bits|=ThirdInsult;
        if (recent(64) || recent(69)) bits|=Calm;
        if (recent(10)) bits|=Bump;
        if (recent(1) || recent(68)) bits|=Block;
        if (recent(58) || recent(59) || recent(35)) bits|=Stare;
        if (recent(56)) bits|=WitnessInsult;
    }
    return bits;
}

bool occupied(int p,int player) {
    return IS_PED_IN_COMBAT(p,0) || IS_PED_IN_MELEE_COMBAT(p) ||
        IS_PED_FLEEING(p) || IS_PED_IN_COVER(p,0,0) || IS_PED_COWERING(p) ||
        IS_PED_GETTING_UP(p) || IS_PED_RAGDOLL(p) || IS_PED_FALLING(p) ||
        IS_PED_INJURED(p) || IS_PED_INCAPACITATED(p) || IS_ENTITY_ON_FIRE(p) ||
        IS_PED_HOGTIED(p) || IS_PED_LASSOED(p) || IS_PED_SWIMMING(p) ||
        IS_PED_SITTING(p) || IS_PED_USING_ANY_SCENARIO(p) ||
        IS_PED_CARRYING_SOMETHING(p) || GET_IS_PED_BEING_ROBBED(p,player,0);
}

void perform(Act action,int p,int hero) {
    switch (action) {
    case Act::Look:
        TASK_LOOK_AT_ENTITY(p,hero,1250,2048,3,0);
        logLine("look\r\n"); break;
    case Act::BackOff:
        TASK_SMART_FLEE_PED(p,hero,9.f,3000,0,1.f,0);
        logLine("back-off\r\n"); break;
    case Act::Yield:
        TASK_HANDS_UP(p,2400,hero,500,0);
        logLine("hands-up\r\n"); break;
    case Act::Escape:
        TASK_SMART_FLEE_PED(p,hero,42.f,8500,0,3.f,0);
        logLine("escape\r\n"); break;
    case Act::Survive:
        TASK_SMART_FLEE_PED(p,hero,55.f,11000,0,3.f,0);
        logLine("hit-escape\r\n"); break;
    case Act::None: break;
    }
}

void scan(int hero,int player,Ms now) {
    Ms dt=lastHero ? now-lastTick : 0;
    chatWait=decay(chatWait,dt);
    voiceWait=decay(voiceWait,dt);
    danger=shot ? 12000 : decay(danger,dt);
    Track* nearby[48];
    int speakers=0;
    static int peds[1024];
    int count=worldGetAllPeds(peds,1024);
    Vec pos=coords(hero);
    bool armed=IS_PED_ARMED(hero,4);
    bool walking=IS_PED_ON_FOOT(hero) && !IS_PED_ON_MOUNT(hero);
    float radius=float(settings.radius);
    for (int k=0;k<count && k<1024;++k) {
        int p=peds[k];
        if (!p || p==hero || !DOES_ENTITY_EXIST(p)) continue;
        unsigned model=GET_ENTITY_MODEL(p);
        if (!isResident(model)) continue;
        Vec at=coords(p), gap=at-pos;
        float d=gap.length2();
        if (d>2500 || IS_ENTITY_A_MISSION_ENTITY(p) || IS_PED_A_PLAYER(p) ||
            IS_ENTITY_DEAD(p) || IS_PED_IN_GROUP(p) ||
            IS_PED_ON_MOUNT(p) || IS_PED_IN_ANY_VEHICLE(p,1)) continue;

        bool writhe=writhing(p), dying=IS_PED_DEAD_OR_DYING(p,1);
        if (dying && !writhe) continue;
        Track& t=track(p,model,now);
        Ms elapsed=now-t.seen;
        bool continuous=elapsed && elapsed<=500 && t.seen==lastTick;
        t.resident.tick(elapsed);
        if (!continuous) {
            t.state.tail=t.state.space=t.state.aim=t.state.alarm=0;
            t.state.cooldown=decay(t.state.cooldown,elapsed);
            t.state.fear=decay(t.state.fear,elapsed);
            t.state.grace=decay(t.state.grace,elapsed);
            t.state.yielded=t.state.wounded=t.state.warned=t.state.fled=false;
            t.state.previous=0;
            t.state.tension=elapsed>=6000 ? 0 : t.state.tension;
        }
        Input i;
        i.dt=continuous ? elapsed : 0;
        i.distance2=d;
        i.signals=observe(p,player,d<=100);
        unsigned edge=i.signals & ~t.state.previous;
        bool down=updateWound(t,p,hero,edge&Hit,writhe,dying);
        if (down || (i.signals&(Hit|NearMiss))) danger=12000;
        i.busy=down || !IS_PED_ON_FOOT(p) || occupied(p,player);
        if (!i.busy) {
            i.gunshot=shot && d<=radius*radius;
            i.visible=(d<=100 || armed || i.gunshot) && HAS_ENTITY_CLEAR_LOS_TO_ENTITY(p,hero,17);
            i.aim=armed && i.visible && IS_PLAYER_FREE_AIMING_AT_ENTITY(player,p);
            i.speaking=d<=100 && IS_ANY_SPEECH_PLAYING(p);
            i.tail=continuous && walking && following(gap,pos-lastPlayer,at-t.pos,elapsed);
            i.crowd=walking && d<1.44f;
        }
        t.pos=at;
        t.seen=now;
        unsigned temperament=(unsigned(p)*2654435761u ^ model)%3;
        Act action=decide(t.state,i,temperament,settings);
        if (i.aim || action==Act::Escape) danger=12000;
        perform(action,p,hero);
        reactVoice(t,p,hero,action,edge,i);
        if (!i.busy && !i.aim && !i.signals && action==Act::None && !t.state.tension &&
            !t.state.fear && !t.resident.hurt && d<=225 && speakers<48)
            nearby[speakers++]=&t;
    }
    chat(nearby,speakers,hero,dt);
    lastTick=now;
    lastPlayer=pos;
    lastHero=hero;
    shot=false;
}

DWORD frame() {
    if (NETWORK_IS_GAME_IN_PROGRESS() || NETWORK_IS_SESSION_STARTED() ||
        IS_PAUSE_MENU_ACTIVE() || IS_SCREEN_FADED_OUT() || GET_MISSION_FLAG() ||
        IS_CINEMATIC_CAM_RENDERING()) {
        reset();
        return 300;
    }
    int player=PLAYER_ID(), hero=PLAYER_PED_ID();
    if (!hero || !IS_PLAYER_PLAYING(player) || !IS_PLAYER_CONTROL_ON(player) ||
        !DOES_ENTITY_EXIST(hero) || IS_ENTITY_DEAD(hero)) {
        reset();
        return 0;
    }
    Ms now=GET_GAME_TIMER();
    if (hero!=lastHero || now-lastTick>1000) reset();
    shot |= IS_PED_SHOOTING(hero) && IS_PED_ARMED(hero,4);
    if (!lastHero || now-lastTick>=200) scan(hero,player,now);
    return 0;
}
