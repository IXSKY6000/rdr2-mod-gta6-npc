// Feed simulated game frames through the production native wrappers.
#include <cstdint>
#include <cassert>
#include <cstdio>
#include "../src/behavior.hpp"
#include "../src/townsfolk.hpp"
#include "../src/residents.hpp"
using namespace frontier;
using Word=uint64_t;
using DWORD=unsigned;
Word hash, args[10], result[3];
unsigned n, now, flag, scans, actions;
bool online, mission, shooting, fallen;
float x;
void nativeInit(Word id) { hash=id; n=0; }
void nativePush64(Word number) { assert(n<10); args[n++]=number; }
Word* nativeCall();
#include "../src/natives.hpp"
using namespace rdr;

int worldGetAllPeds(int* p,int capacity) {
    ++scans;
    assert(capacity>=6);
    for (int j=0;j<6;++j) p[j]=j+1;
    return 6;
}

Word* nativeCall() {
    result[0]=0;
    switch(hash) {
    case 0x10FAB35428CCC9D7: result[0]=online; break;
    case 0xB15CD1CF58771DE1: result[0]=mission; break;
    case 0x4F67E8ECA7D3F667: result[0]=now; break;
    case 0x34616828CD07F1A1: result[0]=shooting; break;
    case 0x096275889B8E0EE0: // hero = 1
    case 0xCB690F680A3EA971: // armed
    case 0xBFFB35986CAAE58C:
    case 0x7964097FCE4C244B:
    case 0xD42BD6EB2E0F1677:
    case 0x01FEE67DB37F59B2:
    case 0xFCDFF7B72D23A1AC: result[0]=1; break;
    case 0xDA76A9F39210D365: result[0]=args[0]==3 ? 0x8F361781 : 0x838F50CE; break;
    case 0x138190F64DB4BBD1: result[0]=args[0]==4; break;
    case 0x460BC76A0E10655E: result[0]=args[0]==5; break;
    case 0x4859F1FC66A6278E: result[0]=args[0]==6; break;
    case 0x47E4E977581C5B55: result[0]=fallen; break;
    case 0xA86D5F069399F44D:
        assert(n==3);
        result[0]=pack(args[0]==1 ? x : x+3.f);
        result[1]=pack(1.f); result[2]=pack(2.f); break;
    case 0x947E43F544B6AB34:
        assert(n==4 && args[1]==0 && args[3]==650);
        result[0]=args[2]==flag; break;
    case 0x69F4BE8C8CC4796C:
        assert(n==6 && args[0]==2 && args[1]==1 && args[2]==1250);
        ++actions; break;
    case 0x22B0D0E37CCB840D:
        assert(n==7 && args[0]==2 && args[1]==1);
        assert(args[2]==pack(actions==1 ? 42.f : actions==2 ? 55.f : 9.f));
        assert(args[5]==pack(actions<=2 ? 3.f : 1.f));
        ++actions; break;
    case 0xF2EAB31979A7F910: assert(false);
    }
    return result;
}
Settings settings;
void logLine(const char*) {}
#include "../src/game.inc"

int main() {
    online=true;
    assert(frame()==300 && scans==0);
    online=false;
    mission=true;
    assert(frame()==300 && scans==0);
    mission=false;
    flag=54;
    frame();
    assert(actions==1 && scans==1);
    now=50; shooting=true;
    frame();
    assert(scans==1);
    now=200; shooting=false;
    frame();
    assert(actions==2);
    now=400; flag=4; fallen=true;
    frame();
    assert(actions==2);
    now=600; flag=0; fallen=false;
    frame();
    assert(actions==3);
    reset();
    for (int j=0;j<45;j++) {
        now+=200; x+=0.25f;
        frame();
    }
    assert(actions>=5);
    std::puts("Simulated host passed: session guards, exclusions, greeting, shot, recovery, following");
}
