// Some builds/mods consume the interaction flag or clear the last bone before
// the next pool scan. Read available gun events now, but only act on a matching
// ped found again in the current scan. Never clear shared damage information.
struct Impact {
    int id, bone;
    unsigned model;
};
struct DamageLog {
    Impact queue[16]{};
    int used=0;
    Ms shotAt=0;
    bool fired=false, held=false;
    void sample(int hero,bool shooting) {
        if (shooting) {
            shotAt=hud.now;
            fired=true;
            if (!held) {
                hud.hit(0,"Tir détecté");
                logLine("shot\r\n");
            }
        }
        held=shooting;
        int count=aiEvents();
        for (int k=0;k<count && k<256;++k) {
            int p=gunVictim(k,hero);
            if (!p || !human(p)) continue;
            int slot=0;
            while (slot<used && queue[slot].id!=p) ++slot;
            if (slot==16) continue;
            if (slot==used) ++used;
            queue[slot]={p,lastBone(p),GET_ENTITY_MODEL(p)};
        }
        if (hud.impact && !hud.target && hud.now-hud.impactAt>=850 && !hud.outcome)
            hud.result(0,"Aucun impact confirmé sur un PNJ");
    }
    const Impact* find(int p,unsigned model) const {
        for (int j=0;j<used;++j)
            if (queue[j].id==p && queue[j].model==model) return &queue[j];
        return nullptr;
    }
    bool recent() const { return fired && hud.now-shotAt<=750; }
};
DamageLog damage{};

const char* location(int bone) {
    switch (bone) {
    case 65478: case 55120: case 6400: return "Tir détecté dans la jambe gauche";
    case 6884: case 43312: case 4186: return "Tir détecté dans la jambe droite";
    case 21030: case 57278: return "Tir détecté à la tête";
    case 14283: case 14284: case 14285: case 14288: return "Tir détecté au cou";
    case 56200: return "Tir détecté au bassin";
    default:
        switch (zone(bone)) {
        case Zone::Leg: return "Tir détecté au pied";
        case Zone::Arm: return "Tir détecté au bras ou à la main";
        case Zone::Torso: return "Tir détecté au torse";
        default: return "PNJ touché, zone inconnue";
        }
    }
}

// Read health even when the previous scan had no gunshot. A stale damage
// flag alone must not trigger a new injury when a different shot goes off.
bool detectHit(Track& t,int hero,const Impact* event,bool interaction,bool continuous,int& bone) {
    Resident& r=t.resident;
    int hp=health(t.id);
    bool lost=continuous && r.hasHealth && hp<r.health;
    r.hasHealth=true;
    r.health=hp;
    bool signal=interaction && !(t.state.previous&Hit);
    bool fallback=lost && damage.recent() && damagedBy(t.id,hero);
    if (!event && !signal && !fallback) return false;
    if (r.hitWait && !lost) return false;
    r.hitWait=450;
    bone=(event && event->bone ? event->bone : lastBone(t.id)) & 0xffff;
    hud.hit(t.id,location(bone));
    logLine(event ? "hit-event\r\n" : signal ? "hit-interaction\r\n" : "hit-health\r\n");
    logLine(hud.impact);
    logLine("\r\n");
    return true;
}

void handleLeg(Resident& r,int p,bool writhe,bool dying) {
    if (!r.down) {
        hud.result(p,"Chute désactivée dans les réglages");
        return;
    }
    if (writhe || dying || IS_PED_INCAPACITATED(p) || IS_PED_HOGTIED(p) ||
        IS_PED_LASSOED(p) || IS_PED_IN_MELEE_COMBAT(p) || IS_ENTITY_ON_FIRE(p) ||
        inWater(p) || IS_PED_CARRYING_SOMETHING(p)) {
        r.down=0;
        hud.result(p,"Réaction laissée au jeu");
        return;
    }
    if (fall(p,int(r.down))) {
        r.confirmFall=900;
        hud.result(p,"Chute demandée au jeu");
        logLine("leg-down\r\n");
    } else {
        r.down=0;
        hud.result(p,"Chute refusée par le jeu");
        logLine("leg-refused\r\n");
    }
}
