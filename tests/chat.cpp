#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "../src/residents.hpp"
#include "../src/townsfolk.hpp"

using namespace frontier;
using Word=uint64_t;
using DWORD=unsigned;
Word hash,args[10],result[3];
unsigned n;
void nativeInit(Word id) { hash=id; n=0; }
void nativePush64(Word number) { assert(n<10); args[n++]=number; }
Word* nativeCall();
#include "../src/natives.hpp"
using namespace rdr;

struct Scene {
    int hour=9, speaking=0;
    float rain=0;
    bool reject=false, missingFlattery=false;
    int looks=0, lines=0, actor=0;
    const char* text=nullptr;
    const char* event=nullptr;
} sim;

int worldGetAllPeds(int*,int) { return 0; }

Word* nativeCall() {
    result[0]=0;
    switch (hash) {
    case 0xC82CF208C2B19199: result[0]=sim.hour; break;
    case 0x931B5F4CC130224B: result[0]=pack(sim.rain); break;
    case 0x729072355FA39EC9: result[0]=int(args[0])==sim.speaking; break;
    case 0xFCDFF7B72D23A1AC: result[0]=1; break;
    case 0x69F4BE8C8CC4796C:
        assert(args[0]!=args[1] && args[1]!=1);
        ++sim.looks;
        break;
    case 0x8E04FEDD28D42462: {
        const auto& cue=*reinterpret_cast<const Speech*>(args[1]);
        assert(cue.listener!=int(args[0]) && cue.listener!=1);
        if (!sim.reject && !(sim.missingFlattery && !std::strcmp(cue.name,"CHAT_FLATTER"))) {
            sim.text=cue.name;
            sim.actor=int(args[0]);
            ++sim.lines;
            result[0]=1;
        }
        break;
    }
    }
    return result;
}

Settings settings;
void logLine(const char* line) { sim.event=line; }
#include "../src/game.inc"

Track people[4];
Track* nearby[]={people,people+1,people+2,people+3};
void prepare(unsigned index) {
    sim={};
    conversation={};
    topic=index;
    danger=voiceWait=chatWait=0;
    for (int j=0;j<4;++j) {
        people[j]={};
        people[j].id=j+2;
        people[j].model=0x838F50CEu;
        people[j].pos.x=(j<2 ? 15.f : 0.f)+j;
    }
}
void advance(int steps) {
    for (int i=0;i<steps;++i) {
        voiceWait=decay(voiceWait,200);
        chatWait=decay(chatWait,200);
        for (auto& t:people) t.resident.tick(200);
        chat(nearby,4,1,200);
    }
}

int main() {
    prepare(0);
    advance(1);
    assert(sim.actor==4 && sim.looks==2 && !std::strcmp(sim.text,"GREET_MORNING"));
    sim.speaking=4;
    advance(15);
    assert(sim.lines==1);
    sim.speaking=0;
    advance(1);
    assert(sim.actor==5 && sim.lines==2 && !conversation.reply);
    assert(people[2].resident.talkWait && people[3].resident.talkWait);
    advance(10);
    assert(sim.lines==2);

    prepare(1);
    advance(1);
    assert(sim.actor==5 && !std::strcmp(sim.text,"HOWS_IT_GOING"));
    advance(7);
    assert(sim.actor==4 && !std::strcmp(sim.text,"GOING_WELL"));
    advance(8);
    assert(sim.actor==5 && !std::strcmp(sim.text,"GLAD_TO_HEAR_THAT"));
    assert(sim.lines==3 && !conversation.reply);

    prepare(2);
    sim.rain=0.5f;
    advance(1);
    assert(!std::strcmp(sim.text,"CHAT_BAD_WEATHER"));
    advance(7);
    assert(!std::strcmp(sim.text,"RESPONSE_BAD_WEATHER"));

    prepare(3);
    advance(9);
    assert(sim.lines==2 && conversation.reply);
    danger=12000;
    advance(12);
    assert(sim.lines==2 && !conversation.reply && !std::strcmp(sim.event,"chat-cancel\r\n"));

    prepare(4);
    sim.missingFlattery=true;
    advance(1);
    assert(sim.lines==1 && !std::strcmp(sim.text,"HOWS_IT_GOING"));
    advance(7);
    assert(sim.lines==2 && !std::strcmp(sim.text,"GOING_WELL"));
    prepare(4);
    sim.reject=true;
    advance(1);
    assert(!conversation.reply && !sim.looks && !std::strcmp(sim.event,"chat-unavailable\r\n"));
    prepare(0);
    sim.hour=19;
    advance(1);
    assert(!std::strcmp(sim.text,"GREET_EVENING"));
    people[2].model=42;
    advance(9);
    assert(sim.lines==1 && !conversation.reply);
    std::puts("Chat passed: nearest pair, glances, time and rain, 3 turns, cooldowns, cancellation and rejected audio");
}
