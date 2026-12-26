#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "../src/residents.hpp"
#include "../src/townsfolk.hpp"

using namespace frontier;
using Word=uint64_t;
using DWORD=unsigned;
Word hash, args[10], result[3];
unsigned n;
void nativeInit(Word id) { hash=id; n=0; }
void nativePush64(Word number) { assert(n<10); args[n++]=number; }
Word* nativeCall();
#include "../src/natives.hpp"
using namespace rdr;

struct Simulation {
    bool event=false, gun=true, human=true, refused=false, ignoresFall=false;
    bool grouped=false, sitting=false, mission=false, online=false;
    int hp=200, attacker=1;
    unsigned model=0x838F50CE, titles=0, rectangles=0, rows=0;
    float previousY=0;
    int bone=0, signal=0, speaker=0, listener=0;
    bool shot=false, writhe=false, dying=false, dead=false, speaking=false;
    bool pair=false, blocked=false, reject=false;
    unsigned falls=0, painCount=0, speeches=0, escapes=0;
    const char* line=nullptr;
    unsigned time=0;
} sim;

int worldGetAllPeds(int* p,int) {
    p[0]=2; p[1]=3;
    return sim.pair ? 2 : 1;
}

Word* nativeCall() {
    result[0]=0;
    switch(hash) {
    case 0x10FAB35428CCC9D7: result[0]=sim.online; break;
    case 0xB15CD1CF58771DE1: result[0]=sim.mission; break;
    case 0xB980061DA992779D: result[0]=sim.human; break;
    case 0x84D0BF2B21862059: result[0]=sim.sitting; break;
    case 0x5891CAC5D4ACFF74: result[0]=sim.grouped && args[0]!=1; break;
    case 0x5CE8DE5909565748: result[0]=sim.event; break;
    case 0xA85E614430EFF816: result[0]=0x18010D37; break;
    case 0x57EC5FA4D4D6AFCA: {
        assert(n==4 && !args[0] && !args[1] && args[3]==9);
        auto data=reinterpret_cast<Word*>(args[2]);
        data[0]=2; data[1]=sim.attacker; data[2]=0x1234;
        result[0]=1; break;
    }
    case 0x705BE297EEBDB95D: result[0]=sim.gun; break;
    case 0xCF8176912DDA4EA5: result[0]=1; break;
    case 0x82368787EA73C0F7: result[0]=sim.hp; break;
    case 0xAF72EC7E1B54539B: result[0]=sim.attacker; break;
    case 0x405224591DF02025:
        assert(n==10 && asFloat(args[0])<0.25f && asFloat(args[1])<0.25f);
        ++sim.rectangles;
        sim.previousY=0; break;
    case 0xFA925AC00EB830B9:
        assert(n==3 && args[0]==10 && !std::strcmp(reinterpret_cast<const char*>(args[1]),"LITERAL_STRING"));
        result[0]=args[2]; break;
    case 0x16794E044C9EFB58: {
        assert(n==3 && asFloat(args[1])<.1f && asFloat(args[2])<.30f);
        assert(sim.previousY<asFloat(args[2]));
        sim.previousY=asFloat(args[2]);
        auto label=reinterpret_cast<const char*>(args[0]);
        if (std::strstr(label,"Orange")) ++sim.titles;
        ++sim.rows;
        break;
    }
    case 0x4F67E8ECA7D3F667: result[0]=sim.time; break;
    case 0x34616828CD07F1A1: result[0]=sim.shot; break;
    case 0x096275889B8E0EE0:
    case 0xCB690F680A3EA971:
    case 0xBFFB35986CAAE58C:
    case 0x7964097FCE4C244B:
    case 0xD42BD6EB2E0F1677:
    case 0x01FEE67DB37F59B2:
    case 0x128F79EDCECE4FD5: result[0]=1; break;
    case 0xFCDFF7B72D23A1AC: result[0]=!sim.blocked; break;
    case 0xDA76A9F39210D365: result[0]=sim.model; break;
    case 0xA86D5F069399F44D:
        result[0]=pack(args[0]==1 ? 0.f : float(args[0])+2.f);
        result[1]=result[2]=0; break;
    case 0x947E43F544B6AB34: result[0]=args[2]==unsigned(sim.signal); break;
    case 0x47E4E977581C5B55: result[0]=sim.falls>0 && !sim.ignoresFall && sim.time<15200; break;
    case 0xDEB6D52126E7D640: result[0]=sim.writhe; break;
    case 0x3317DEDB88C95038: result[0]=sim.dying; break;
    case 0x7D5B1F88E7504BBA: result[0]=args[0]==2 && sim.dead; break;
    case 0xD75960F6BD9EA49C:
        assert(n==2);
        *reinterpret_cast<int*>(args[1])=sim.bone;
        result[0]=1; break;
    case 0xAE99FB955581844A:
        assert(n==7 && args[0]==2 && args[1]==15000 && args[2]==15000);
        assert(args[3]==0 && args[4]==0 && args[5]==1 && args[6]==0);
        ++sim.falls;
        result[0]=!sim.refused; break;
    case 0x22B0D0E37CCB840D: ++sim.escapes; break;
    case 0x729072355FA39EC9: result[0]=sim.speaking && args[0]==2; break;
    case 0xBC9AE166038A5CEC:
        assert(n==5 && args[0]==2 && !args[4]);
        ++sim.painCount; break;
    case 0x8E04FEDD28D42462: {
        assert(n==2);
        auto& s=*reinterpret_cast<const Speech*>(args[1]);
        assert(!s.network && !s.voice && s.params==0x3CA9FB81);
        assert(s.listener!=int(args[0]));
        if (!sim.reject) {
            sim.line=s.name;
            sim.speaker=args[0];
            sim.listener=s.listener;
            ++sim.speeches;
            result[0]=1;
        }
        break;
    }
    }
    return result;
}
Settings settings;
void logLine(const char*) {}
#include "../src/game.inc"

void start() { reset(); sim={}; settings={}; }
void step(int times=1) {
    for (int j=0;j<times;++j) { sim.time+=200; frame(); }
}
int main() {
    static_assert(zone(55120)==Zone::Leg && zone(6884)==Zone::Leg);
    static_assert(zone(14413)==Zone::Torso && zone(37873)==Zone::Arm);
    static_assert(zone(21030)==Zone::Other && zone(0)==Zone::Other);
    start();
    sim.signal=4; sim.bone=55120;
    step(3);
    assert(sim.falls==1 && sim.painCount==1 && !sim.escapes);
    sim.signal=0;
    step(30);
    assert(sim.speeches==1 && !std::strcmp(sim.line,"SERIOUSLY_WOUNDED_HELP"));
    step(65);
    assert(!sim.escapes && sim.falls==1 && sim.painCount>=1);
    auto count=sim.speeches+sim.painCount;
    step(40);
    assert(sim.speeches+sim.painCount==count);
    start();
    sim.signal=4; sim.bone=37873;
    step();
    assert(sim.falls==0 && sim.escapes==1 && sim.painCount==1);
    start();
    sim.writhe=sim.dying=true; sim.bone=6884; sim.signal=4;
    step();
    assert(!sim.falls && !sim.escapes && sim.speeches==1);
    sim.dead=true;
    step(60);
    assert(sim.speeches==1 && !sim.painCount);
    start();
    sim.writhe=sim.reject=true;
    step();
    assert(sim.painCount==1 && !sim.speeches);
    start();
    settings.legDownMs=0; settings.painVoices=false;
    sim.signal=4; sim.bone=55120;
    step();
    assert(!sim.painCount && !sim.falls && sim.escapes==1);
    start();
    sim.signal=10;
    step();
    assert(sim.speeches==1 && sim.listener==1 && !std::strcmp(sim.line,"BUMP"));
    start();
    sim.pair=true;
    step(16);
    assert(sim.speeches==1 && sim.speaker==2 && sim.listener==3);
    sim.speaking=true;
    step(14);
    assert(sim.speeches==1);
    sim.speaking=false;
    step();
    assert(sim.speeches==2 && sim.speaker==3 && sim.listener==2);
    step(60);
    assert(sim.speeches==2);
    start();
    sim.pair=true;
    step(16);
    sim.shot=true;
    step();
    sim.shot=false;
    step(25);
    assert(!conversation.reply && sim.speeches==1);
    start();
    sim.pair=true;
    step(16);
    sim.pair=false;
    step(20);
    assert(sim.speeches==1 && !conversation.reply);
    start();
    sim.pair=sim.blocked=true;
    step(50);
    assert(!sim.speeches);
    start();
    settings.conversations=false;
    sim.pair=true;
    step(50);
    assert(!sim.speeches);
    start();
    step();
    assert(sim.titles==1 && sim.rectangles==2 && sim.rows==2);
    sim.time+=16; frame();
    assert(sim.titles==2 && sim.rows==4); // HUD runs between pool scans.
    settings.showHUD=false;
    step();
    assert(sim.titles==2 && sim.rectangles==4);
    start();
    sim.online=true;
    step();
    assert(!sim.rows && !sim.rectangles);
    sim.online=false; sim.mission=true;
    step();
    assert(sim.titles==1 && sim.rows==2);
    start();
    step();
    sim.model=0x4321; // An adult human outside the old model list.
    sim.event=true; sim.bone=43312; sim.time+=16;
    frame();
    sim.event=false; sim.bone=0; step();
    assert(sim.falls==1 && std::strstr(hud.impact,"jambe droite"));
    assert(std::strstr(hud.outcome,"demandée"));
    step();
    assert(std::strstr(hud.outcome,"détectée"));
    start();
    sim.event=true; sim.attacker=3; sim.bone=6884;
    step();
    assert(!sim.falls && !hud.impact);
    sim.attacker=1; sim.gun=false;
    step();
    assert(!sim.falls && !hud.impact);
    start();
    step();
    sim.shot=true; sim.bone=55120; sim.hp=160;
    step();
    assert(sim.falls==1 && std::strstr(hud.impact,"jambe gauche"));
    start();
    step();
    sim.shot=true; sim.bone=55120; sim.hp=140; sim.attacker=3;
    step();
    assert(!sim.falls && hud.target==0);
    sim.shot=false; step(5);
    assert(std::strstr(hud.outcome,"Aucun impact"));
    start();
    sim.event=true; sim.signal=4; sim.bone=6884; sim.refused=true;
    step();
    assert(sim.falls==1 && std::strstr(hud.outcome,"refusée"));
    start();
    sim.bone=6884; sim.signal=4; sim.ignoresFall=true;
    step(8);
    assert(sim.falls==1 && std::strstr(hud.outcome,"non confirmée"));
    start();
    settings.externalDamage=true; settings.pdoLoaded=true;
    sim.signal=4; sim.bone=6884;
    step(20);
    assert(!sim.falls && !sim.escapes && !sim.painCount);
    assert(std::strstr(hud.status,"PDO") && std::strstr(hud.outcome,"externe"));
    start();
    sim.signal=4;
    step();
    assert(std::strstr(hud.impact,"zone inconnue") && !sim.falls);
    start();
    sim.pair=sim.sitting=sim.grouped=true;
    step(16);
    assert(sim.speeches==1);
    std::puts("HUD and damage checks passed: frame timing, direct events, health fallback, denied or unconfirmed falls, PDO, grouped chat");
    std::puts("Wounds and voices passed: impact zones, cooldowns, native writhe, death, fallback, dialogue turns and interruptions");
}
