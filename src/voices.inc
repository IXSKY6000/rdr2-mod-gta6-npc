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

bool updateWound(Track& t,int p,int hero,bool hit,int bone,bool writhe,bool dying,Ms elapsed) {
    Resident& r=t.resident;
    if (writhe && !r.wasWrithing) {
        r.cries=0;
        report("writhe\r\n","PNJ au sol en souffrance");
    }
    r.wasWrithing=writhe;
    if (settings.externalDamage) {
        if (hit) {
            r.externalWait=15000;
            hud.result(p,"Réaction confiée au mod externe");
        }
        return writhe || dying || r.externalWait;
    }
    if (r.confirmFall) {
        if (IS_PED_RAGDOLL(p) || writhe) {
            r.confirmFall=0;
            hud.result(p,"Chute détectée par le jeu");
            logLine("fall-confirmed\r\n");
        } else if (!(r.confirmFall=decay(r.confirmFall,elapsed))) {
            r.down=0;
            hud.result(p,"Chute non confirmée par le jeu");
            logLine("fall-unconfirmed\r\n");
        }
    }
    if (hit && !dying) {
        Zone part=zone(bone);
        r.wound(part,settings.legDownMs);
        if (part==Zone::Leg) handleLeg(r,p,writhe,dying);
    }
    if (writhe || dying) {
        r.down=r.confirmFall=0;
        hud.result(p,writhe ? "Agonie détectée par le jeu" : "Blessure grave, jeu prioritaire");
    }
    if (settings.painVoices && (writhe || r.hurt || r.down) &&
        !r.painWait && !voiceWait && freeVoice(p) && !inWater(p)) {
        bool played=false;
        if (r.cries>0 || writhe) {
            const char* name=(r.cries%2) ? "SERIOUSLY_WOUNDED_HELP" : "SERIOUSLY_WOUNDED_MOAN";
            played=speak(p,hero,name);
            if (!played && r.cries%2) played=speak(p,hero,"PANIC_HELP");
        }
        if (!played) pain(p);
        if (played) report("wounded-speech\r\n","Appel à l’aide ou plainte du blessé");
        else report("pain\r\n","Cri de douleur demandé");
        ++r.cries;
        r.painWait=3400+(unsigned(p)+r.cries*673u)%1800;
        voiceWait=900;
    }
    return writhe || dying || r.down;
}

void reactVoice(Track& t,int p,int hero,Act a,unsigned edge,const Input& i) {
    if (!settings.reactions || i.busy || voiceWait ||
        (t.resident.talkWait && a!=Act::Escape && a!=Act::Yield) ||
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
        report("reaction-speech\r\n","Réaction vocale du passant");
        t.resident.talkWait=6000;
        voiceWait=1700;
    }
}

bool withinEarshot(const Track& a,const Track& b) {
    Vec gap=a.pos-b.pos;
    return a.id!=b.id && gap.length2()<=4.5f*4.5f && gap.z*gap.z<2.25f;
}

bool together(const Track& a,const Track& b) {
    return withinEarshot(a,b) && HAS_ENTITY_CLEAR_LOS_TO_ENTITY(a.id,b.id,17);
}

// Speech contexts only. The native picks a variation from the speaker's own bank.
struct Dialogue {
    const char* opening;
    const char* answer;
    const char* closing=nullptr;
};
Dialogue smallTalk(unsigned index) {
    switch (index%5) {
    case 0: {
        int hour=int(*invoke(0xC82CF208C2B19199)); // GET_CLOCK_HOURS
        const char* greeting=hour>=5 && hour<12 ? "GREET_MORNING" :
                             hour>=18 && hour<23 ? "GREET_EVENING" : "GREET_GENERAL_STRANGER";
        return {greeting,"GREET_GENERAL_FAMILIAR"};
    }
    case 1: return {"HOWS_IT_GOING","GOING_WELL","GLAD_TO_HEAR_THAT"};
    case 2:
        if (asFloat(*invoke(0x931B5F4CC130224B))>0.1f) // GET_RAIN_LEVEL
            return {"CHAT_BAD_WEATHER","RESPONSE_BAD_WEATHER"};
        return {"WHATS_THE_LATEST","CHAT_RESPONSE_B"};
    case 3: return {"HOWS_IT_GOING","GOING_BADLY","SORRY_TO_HEAR_THAT"};
    default: return {"CHAT_FLATTER","FLATTER_RESPONSE"};
    }
}

const char* closingLine=nullptr;
void endChat(const char* reason,const char* message) {
    report(reason,message);
    conversation={};
    closingLine=nullptr;
}

void chat(Track** nearby,int count,int hero,Ms dt) {
    if (!conversation.reply && (chatWait || voiceWait || count<2)) return;
    if (!settings.conversations || danger || IS_ANY_SPEECH_PLAYING(hero) ||
        inConversation(hero)) {
        if (conversation.reply) endChat("chat-cancel\r\n","Discussion interrompue");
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
            endChat("chat-cancel\r\n","Discussion interrompue");
            return;
        }
        if (conversation.age<1400 || IS_ANY_SPEECH_PLAYING(a->id) || voiceWait) return;
        if (!speak(b->id,a->id,conversation.reply)) {
            endChat("chat-unavailable\r\n","Réplique indisponible");
            return;
        }
        TASK_LOOK_AT_ENTITY(b->id,a->id,1500,2048,3,0);
        voiceWait=1600;
        if (!closingLine) {
            endChat("chat-reply\r\n","Un passant répond");
            return;
        }
        report("chat-reply\r\n","Un passant répond");
        conversation={conversation.second,conversation.first,0,closingLine};
        closingLine=nullptr;
        return;
    }

    // Prefer a nearby pair within speaking distance, regardless of entity pool order.
    chatWait=800;
    Vec player=coords(hero);
    Track *a=nullptr,*b=nullptr;
    float best=0;
    for (int j=0;j<count;++j) {
        Track& first=*nearby[j];
        if (first.resident.talkWait || !freeVoice(first.id)) continue;
        float distance=(first.pos-player).length2();
        for (int k=j+1;k<count;++k) {
            Track& second=*nearby[k];
            if (second.resident.talkWait || !withinEarshot(first,second)) continue;
            float score=distance+(second.pos-player).length2()+3*(first.pos-second.pos).length2();
            if ((a && score>=best) || !freeVoice(second.id) || !together(first,second)) continue;
            a=&first;
            b=&second;
            best=score;
        }
    }
    if (!a) return;
    if (topic%2) {
        Track* tmp=a; a=b; b=tmp;
    }
    unsigned theme=topic++%5;
    Dialogue lines=smallTalk(theme);
    if (!speak(a->id,b->id,lines.opening)) {
        // Some voice banks lack time-specific greetings, weather or flattery.
        bool canFallback=theme==0 || theme==2 || theme==4;
        lines={"HOWS_IT_GOING","GOING_WELL","GLAD_TO_HEAR_THAT"};
        if (!canFallback || !speak(a->id,b->id,lines.opening)) {
            a->resident.talkWait=4500;
            report("chat-unavailable\r\n","Réplique indisponible");
            return;
        }
    }
    report("chat-start\r\n","Deux passants discutent");
    TASK_LOOK_AT_ENTITY(a->id,b->id,1600,2048,3,0);
    TASK_LOOK_AT_ENTITY(b->id,a->id,1600,2048,3,0);
    conversation={{a->id,a->model},{b->id,b->model},0,lines.answer};
    closingLine=lines.closing;
    a->resident.talkWait=b->resident.talkWait=16000+topic%5*800;
    chatWait=settings.chatIntervalMs;
    voiceWait=1400;
}
