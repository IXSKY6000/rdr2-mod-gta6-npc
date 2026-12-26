// Display captured events every rendered frame, independently of the 200 ms scan.
// Hit and outcome have reserved rows so a crowd fleeing can't hide the diagnosis.
struct Overlay {
    struct Line { const char* text; Ms time; };
    Line recent[3]{};
    Ms now=0, impactAt=0;
    int target=0;
    const char* impact=nullptr;
    const char* outcome=nullptr;
    char status[96]{};

    void add(const char* label) {
        for (auto& row:recent) {
            if (row.text==label && now-row.time<1200) return;
        }
        recent[2]=recent[1];
        recent[1]=recent[0];
        recent[0]={label,now};
    }
    void hit(int p,const char* label) {
        target=p;
        impactAt=now;
        impact=label;
        outcome=nullptr;
    }
    void result(int p,const char* label) {
        if (impact && target==p) outcome=label;
    }
    void counts(int people) {
        const char* mode=!settings.externalDamage ? "Actif" :
            settings.pdoLoaded ? "PDO détecté" : "Dégâts externes";
        snprintf(status,sizeof status,"%s   /   %d PNJ %s",mode,people,people==1 ? "suivi" : "suivis");
    }
    static void line(const char* text,float y,int r,int g,int b,float size) {
        // Older HUD display calls are no-ops since game build 1436.
        invoke(0xA1253A3C870B6843,0.f,size);
        invoke(0x16FA5CE47F184F1E,r,g,b,255);
        auto str=reinterpret_cast<const char*>(*invoke(0xFA925AC00EB830B9,10,"LITERAL_STRING",text));
        if (str) invoke(0x16794E044C9EFB58,str,0.036f,y);
    }
    void draw(const char* pause=nullptr) const {
        if (!settings.showHUD) return;
        bool showHit=!pause && impact && now-impactAt<7000;
        int rows=2;
        if (showHit) rows+=outcome ? 2 : 1;
        if (!pause) for (auto row:recent) if (row.text && now-row.time<4800) ++rows;
        constexpr float step=0.031f, top=0.042f;
        float height=0.017f+step*rows;
        float center=top+height/2;
        invoke(0x405224591DF02025,0.175f,center,0.3f,height,15,15,18,174,0,0);
        invoke(0x405224591DF02025,0.026f,center,0.002f,height,244,146,52,245,0,0);
        float y=top+0.002f;
        line("Frontier Reactions  /  Orange  0.3",y,255,164,72,0.37f);
        y+=step+0.005f;
        line(pause ? pause : status,y,199,215,220,0.30f);
        if (showHit) {
            line(impact,y+=step,255,205,127,0.32f);
            if (outcome) line(outcome,y+=step,255,246,227,0.30f);
        }
        if (!pause) for (auto row:recent)
            if (row.text && now-row.time<4800) line(row.text,y+=step,233,238,238,0.30f);
    }
};
Overlay hud{};

void report(const char* key,const char* text) {
    logLine(key);
    hud.add(text);
}
