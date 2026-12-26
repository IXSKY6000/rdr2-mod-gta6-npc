#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include "hook.hpp"
#include "natives.hpp"
#include "townsfolk.hpp"
#include "residents.hpp"

namespace {
using namespace frontier;
using namespace rdr;
HMODULE module;
Settings settings;
wchar_t ini[MAX_PATH], logPath[MAX_PATH];
bool debug;

bool configure() {
    DWORD length=GetModuleFileNameW(module,ini,MAX_PATH);
    if (length<4 || length>=MAX_PATH) return false;
    lstrcpyW(ini+length-4,L".ini");
    lstrcpyW(logPath,ini);
    lstrcpyW(logPath+length-4,L".log");
    auto read=[](const wchar_t* key,unsigned value,unsigned low,unsigned high) {
        unsigned n=GetPrivateProfileIntW(L"FrontierReactions",key,value,ini);
        return (n>=low && n<=high) ? n : value;
    };
    settings.enabled=read(L"Enabled",1,0,1);
    settings.showHUD=read(L"ShowHUD",1,0,1);
    settings.pdoLoaded=GetModuleHandleW(L"PedDamageOverhaul.asi") ||
                       GetModuleHandleW(L"PDO.asi");
    unsigned mode=read(L"DamageMode",0,0,2);
    settings.externalDamage=mode==2 || (mode==0 && settings.pdoLoaded);
    settings.followMs=read(L"FollowMs",6000,3000,20000);
    settings.spaceMs=read(L"PersonalSpaceMs",3500,2000,15000);
    settings.radius=read(L"ShotRadius",30,10,50);
    settings.handsUp=read(L"HandsUp",1,0,1);
    settings.legDownMs=read(L"LegDownMs",15000,0,60000);
    settings.chatIntervalMs=read(L"ChatIntervalMs",6000,4000,60000);
    settings.painVoices=read(L"PainVoices",1,0,1);
    settings.reactions=read(L"Reactions",1,0,1);
    settings.conversations=read(L"Conversations",1,0,1);
    debug=read(L"Debug",0,0,1);
    return true;
}

void logLine(const char* line, bool start=false) {
    if (!debug && !start) return;
    HANDLE f=CreateFileW(logPath,FILE_APPEND_DATA,FILE_SHARE_READ,nullptr,
                         start ? CREATE_ALWAYS : OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (f!=INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(f,line,lstrlenA(line),&written,nullptr);
        CloseHandle(f);
    }
}

#include "game.inc"

void run() {
    if (!configure()) { for (;;) scriptWait(1000); }
    logLine("Frontier Reactions Orange 0.3 loaded\r\n",true);
    for (;;) scriptWait(frame());
}
}

extern "C" BOOL WINAPI DllMain(HMODULE instance,DWORD reason,LPVOID) {
    if (reason==DLL_PROCESS_ATTACH) {
        module=instance;
        scriptRegister(instance,run);
    } else if (reason==DLL_PROCESS_DETACH) {
        scriptUnregister(instance);
    }
    return TRUE;
}
