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

#include "hud.inc"
#include "damage.inc"
#include "voices.inc"

void reset() {
    if (lastHero) for (auto& t:tracks) t={};
    conversation={};
    closingLine=nullptr;
    hud={};
    damage={};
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

bool unavailable(int p,int player) {
    return IS_PED_IN_COMBAT(p,0) || IS_PED_IN_MELEE_COMBAT(p) ||
        IS_PED_FLEEING(p) || IS_PED_IN_COVER(p,0,0) || IS_PED_COWERING(p) ||
        IS_PED_GETTING_UP(p) || IS_PED_RAGDOLL(p) || IS_PED_FALLING(p) ||
        IS_PED_INJURED(p) || IS_PED_INCAPACITATED(p) || IS_ENTITY_ON_FIRE(p) ||
        IS_PED_HOGTIED(p) || IS_PED_LASSOED(p) || IS_PED_SWIMMING(p) ||
        IS_PED_CARRYING_SOMETHING(p) || GET_IS_PED_BEING_ROBBED(p,player,0);
}

void perform(Act action,int p,int hero) {
    switch (action) {
    case Act::Look:
        TASK_LOOK_AT_ENTITY(p,hero,1250,2048,3,0);
        report("look\r\n","Regard vers le joueur demandé"); break;
    case Act::BackOff:
        TASK_SMART_FLEE_PED(p,hero,9.f,3000,0,1.f,0);
        report("back-off\r\n","Prise de distance demandée"); break;
    case Act::Yield:
        TASK_HANDS_UP(p,2400,hero,500,0);
        report("hands-up\r\n","Ordre de lever les mains"); break;
    case Act::Escape:
        TASK_SMART_FLEE_PED(p,hero,42.f,8500,0,3.f,0);
        report("escape\r\n","Fuite demandée au témoin"); break;
    case Act::Survive:
        TASK_SMART_FLEE_PED(p,hero,55.f,11000,0,3.f,0);
        report("hit-escape\r\n","Fuite du blessé demandée"); break;
    case Act::None: break;
    }
}

void scan(int hero,int player,Ms now) {
    Ms dt=lastHero ? now-lastTick : 0;
    chatWait=decay(chatWait,dt);
    voiceWait=decay(voiceWait,dt);
    danger=shot ? 12000 : decay(danger,dt);
    Track* nearby[48];
    int speakers=0, people=0;
    static int peds[1024];
    int count=worldGetAllPeds(peds,1024);
    Vec pos=coords(hero);
    bool armed=IS_PED_ARMED(hero,4);
    int heroGroup=IS_PED_IN_GROUP(hero) ? pedGroup(hero) : -1;
    bool walking=IS_PED_ON_FOOT(hero) && !IS_PED_ON_MOUNT(hero);
    float radius=float(settings.radius);
    for (int k=0;k<count && k<1024;++k) {
        int p=peds[k];
        if (!p || p==hero || !DOES_ENTITY_EXIST(p)) continue;
        unsigned model=GET_ENTITY_MODEL(p);
        bool social=isResident(model);
        if (!social && !human(p)) continue;
        const Impact* event=damage.find(p,model);
        Vec at=coords(p), gap=at-pos;
        float d=gap.length2();
        bool grouped=IS_PED_IN_GROUP(p);
        if (d>2500 || IS_ENTITY_A_MISSION_ENTITY(p) || IS_PED_A_PLAYER(p) || childPed(p) ||
            (grouped && heroGroup>=0 && pedGroup(p)==heroGroup) ||
            IS_PED_ON_MOUNT(p) || IS_PED_IN_ANY_VEHICLE(p,1)) {
            if (event) {
                hud.hit(p,location(event->bone & 0xffff));
                hud.result(p,"PNJ hors périmètre du mod");
            }
            continue;
        }
        bool dead=IS_ENTITY_DEAD(p);
        if (dead && !event && !damage.recent() && hud.target!=p) continue;
        bool writhe=!dead && writhing(p), dying=dead || IS_PED_DEAD_OR_DYING(p,1);
        if (!dying || writhe) ++people;
        Track& t=track(p,model,now);
        Ms elapsed=now-t.seen;
        bool continuous=elapsed && elapsed<=500 && t.seen==lastTick;
        t.resident.tick(elapsed);
        if (!continuous) {
            t.resident.confirmFall=0;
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
        i.signals=dead ? 0u : observe(p,player,social && d<=100);
        int bone=0;
        bool hit=detectHit(t,hero,event,i.signals&Hit,continuous,bone);
        if (hit) {
            i.signals|=Hit;
            t.state.previous&=~Hit;
        }
        Vec previousPosition=t.pos;
        t.pos=at;
        t.seen=now;
        if (dying && !writhe) {
            if (hit) danger=12000;
            hud.result(p,dead ? "PNJ mort" : "Blessure grave, jeu prioritaire");
            t.state.previous=i.signals;
            continue;
        }
        unsigned edge=i.signals & ~t.state.previous;
        bool down=updateWound(t,p,hero,hit,bone,writhe,dying,elapsed);
        if (down || (i.signals&(Hit|NearMiss))) danger=12000;
        // Beyond the resident list, only react to damage. Never direct
        // conversations or ambient tasks at arbitrary story or combat peds.
        if (!social) {
            t.state.previous=i.signals;
            continue;
        }
        bool blocked=down || unavailable(p,player);
        bool inActivity=grouped || IS_PED_SITTING(p) || IS_PED_USING_ANY_SCENARIO(p);
        i.busy=blocked || inActivity || !IS_PED_ON_FOOT(p);
        i.aim=armed && !blocked && IS_PLAYER_FREE_AIMING_AT_ENTITY(player,p);
        if (!i.busy) {
            i.gunshot=shot && d<=radius*radius;
            i.visible=(d<=100 || armed || i.gunshot) && HAS_ENTITY_CLEAR_LOS_TO_ENTITY(p,hero,17);
            i.aim=i.aim && i.visible;
            i.speaking=d<=100 && IS_ANY_SPEECH_PLAYING(p);
            i.tail=continuous && walking && following(gap,pos-lastPlayer,at-previousPosition,elapsed);
            i.crowd=walking && d<1.44f;
            if (edge&Greet) report("greet\r\n","Salutation détectée");
            if (edge&Calm) report("calm\r\n","Tension apaisée");
            if (edge&(Insult|SecondInsult|ThirdInsult)) report("insult\r\n","Provocation détectée");
            if (edge&Bump) report("bump\r\n","Bousculade détectée");
            if (edge&NearMiss) report("near-miss\r\n","Un tir a frôlé un passant");
            if (i.aim && !t.state.aim) report("aim\r\n","Passant mis en joue");
        }
        unsigned temperament=(unsigned(p)*2654435761u ^ model)%3;
        Act action=decide(t.state,i,temperament,settings);
        if (i.aim || action==Act::Escape) danger=12000;
        if (action==Act::Look && t.state.warned)
            hud.add(i.tail ? "Filature remarquée" : "Passant gêné par la proximité");
        perform(action,p,hero);
        reactVoice(t,p,hero,action,edge,i);
        if (!blocked && (!i.busy || inActivity) && !i.aim && !i.signals &&
            action==Act::None && !t.state.tension && !t.state.fear && !t.resident.hurt &&
            d<=400 && speakers<48)
            nearby[speakers++]=&t;
    }
    hud.counts(people);
    chat(nearby,speakers,hero,dt);
    damage.used=0;
    lastTick=now;
    lastPlayer=pos;
    lastHero=hero;
    shot=false;
}

DWORD frame() {
    if (NETWORK_IS_GAME_IN_PROGRESS() || NETWORK_IS_SESSION_STARTED() ||
        IS_PAUSE_MENU_ACTIVE() || IS_SCREEN_FADED_OUT() || IS_CINEMATIC_CAM_RENDERING()) {
        reset();
        return 300;
    }
    if (!settings.enabled || GET_MISSION_FLAG()) {
        reset();
        hud.draw(settings.enabled ? "En pause pendant la mission" : "Mod désactivé dans le fichier INI");
        return 0;
    }
    int player=PLAYER_ID(), hero=PLAYER_PED_ID();
    if (!hero || !IS_PLAYER_PLAYING(player) || !IS_PLAYER_CONTROL_ON(player) ||
        !DOES_ENTITY_EXIST(hero) || IS_ENTITY_DEAD(hero)) {
        reset();
        return 0;
    }
    Ms now=GET_GAME_TIMER();
    if (hero!=lastHero || now-lastTick>1000) reset();
    hud.now=now;
    bool shooting=IS_PED_SHOOTING(hero);
    damage.sample(hero,shooting);
    shot |= shooting;
    if (!lastHero || now-lastTick>=200) scan(hero,player,now);
    hud.draw();
    return 0;
}
