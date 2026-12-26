// One exchange at a time. Only keys survive between scans, never game pointers.
struct SpeakerKey {
    int id;
    unsigned model;
    bool matches(const Track& t) const { return t.id==id && t.model==model; }
};
struct Exchange {
    SpeakerKey first,second;
    Ms age;
    const char* reply;
};
Exchange conversation{};
Ms chatWait=0, voiceWait=0, danger=0;
unsigned topic=0;

bool freeVoice(int p) {
    return !IS_ANY_SPEECH_PLAYING(p) && !inConversation(p) && !speechDisabled(p);
}

bool updateWound(Track& t, int p, int hero, bool hit, bool writhe, bool dying) {
    Resident& r=t.resident;
    if (writhe && !r.wasWrithing) r.cries=0;
    r.wasWrithing=writhe;
    if (hit && !dying) {
        Zone part=zone(lastBone(p));
        r.wound(part,settings.legDownMs);
        // Never replace an active native wound animation, restraint or struggle.
        if (part==Zone::Leg && r.down && !writhe && !IS_PED_INCAPACITATED(p) &&
            !IS_PED_HOGTIED(p) && !IS_PED_LASSOED(p) && !IS_PED_IN_MELEE_COMBAT(p) &&
            !IS_ENTITY_ON_FIRE(p) && !inWater(p) && !IS_PED_CARRYING_SOMETHING(p)) {
            if (fall(p,int(r.down))) logLine("leg-down\r\n");
            else r.down=0;
        } else if (part==Zone::Leg) r.down=0;
    }
    if (writhe || dying) r.down=0;
    if (settings.painVoices && (writhe || r.hurt || r.down) &&
        !r.painWait && !voiceWait && freeVoice(p) && !inWater(p)) {
        bool played=false;
        if (r.cries>0 || writhe) {
            const char* name=(r.cries%2) ? "SERIOUSLY_WOUNDED_HELP" : "SERIOUSLY_WOUNDED_MOAN";
            played=speak(p,hero,name);
            if (!played && r.cries%2) played=speak(p,hero,"PANIC_HELP");
        }
        if (!played) pain(p);
        logLine(played ? "wounded-speech\r\n" : "pain\r\n");
        ++r.cries;
        r.painWait=3400+(unsigned(p)+r.cries*673u)%1800;
        voiceWait=900;
    }
    return writhe || dying || r.down;
}

void reactVoice(Track& t,int p,int hero,Act a,unsigned edge,const Input& i) {
    if (!settings.reactions || i.busy || voiceWait || t.resident.talkWait ||
        t.resident.hurt || i.distance2>400 || !freeVoice(p)) return;
    const char* line=nullptr;
    if (a==Act::Yield) line="INTIMIDATED_GEN";
    else if (a==Act::Escape) line="PANIC_COMMUNICATE";
    else if (a==Act::BackOff) line="GET_AWAY_FROM_ME";
    else if (a==Act::Look) {
        if (edge&Bump) line="BUMP";
        else if (edge&(Insult|SecondInsult|ThirdInsult)) line="INSULT_RESPONSE";
        else if (edge&Greet) line="GREET_GENERAL_STRANGER";
        else if (i.tail) line="PLAYER_FOLLOWING";
        else if (i.crowd || (edge&Stare)) line="PLAYER_LOITERING";
        else if (i.gunshot || (edge&WitnessInsult)) line="GENERIC_SHOCKED_MED";
    }
    if (line && speak(p,hero,line)) {
        logLine("reaction-speech\r\n");
        t.resident.talkWait=6000;
        voiceWait=1700;
    }
}

bool together(const Track& a,const Track& b) {
    Vec gap=a.pos-b.pos;
    return gap.length2()<=16 && gap.z*gap.z<2.25f &&
           HAS_ENTITY_CLEAR_LOS_TO_ENTITY(a.id,b.id,17);
}

void chat(Track** nearby,int count,int hero,Ms dt) {
    if (!settings.conversations || danger || IS_ANY_SPEECH_PLAYING(hero) ||
        inConversation(hero)) {
        conversation={};
        return;
    }
    if (conversation.reply) {
        Track *a=nullptr,*b=nullptr;
        for (int j=0;j<count;++j) {
            if (conversation.first.matches(*nearby[j])) a=nearby[j];
            if (conversation.second.matches(*nearby[j])) b=nearby[j];
        }
        conversation.age+=dt;
        if (!a || !b || conversation.age>6500 || !together(*a,*b) ||
            inConversation(a->id) || !freeVoice(b->id)) {
            conversation={};
            return;
        }
        if (conversation.age<1800 || IS_ANY_SPEECH_PLAYING(a->id) || voiceWait) return;
        if (speak(b->id,a->id,conversation.reply)) {
            logLine("chat-reply\r\n");
            voiceWait=2000;
        }
        conversation={};
        return;
    }
    if (chatWait || voiceWait || count<2) return;
    chatWait=1000;
    for (int j=0;j<count;++j) {
        Track& a=*nearby[j];
        if (a.resident.talkWait || !freeVoice(a.id)) continue;
        for (int k=j+1;k<count;++k) {
            Track& b=*nearby[k];
            if (b.resident.talkWait || !together(a,b) || !freeVoice(b.id)) continue;
            bool question=(topic++%2)!=0;
            const char* start=question ? "WHATS_THE_LATEST" : "GREET_GENERAL_STRANGER";
            const char* reply=question ? "CHAT_RESPONSE_B" : "GREET_GENERAL_FAMILIAR";
            if (!speak(a.id,b.id,start)) {
                a.resident.talkWait=4500;
                return;
            }
            logLine("chat-start\r\n");
            conversation={{a.id,a.model},{b.id,b.model},0,reply};
            a.resident.talkWait=b.resident.talkWait=25000;
            chatWait=settings.chatIntervalMs;
            voiceWait=1500;
            return;
        }
    }
}
