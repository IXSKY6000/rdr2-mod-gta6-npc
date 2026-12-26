#pragma once
#include <stdint.h>

// Script Hook RDR2 x64 exports. Each argument occupies a 64-bit slot.
// RDR2 vector results occupy three slots, with a float in the low word of each.
using Word = uint64_t;
extern "C" {
__declspec(dllimport) void nativeInit(Word) asm("?nativeInit@@YAX_K@Z");
__declspec(dllimport) void nativePush64(Word) asm("?nativePush64@@YAX_K@Z");
__declspec(dllimport) Word* nativeCall() asm("?nativeCall@@YAPEA_KXZ");
__declspec(dllimport) void scriptRegister(HMODULE,void(*)()) asm("?scriptRegister@@YAXPEAUHINSTANCE__@@P6AXXZ@Z");
__declspec(dllimport) void scriptUnregister(HMODULE) asm("?scriptUnregister@@YAXPEAUHINSTANCE__@@@Z");
__declspec(dllimport) void scriptWait(DWORD) asm("?scriptWait@@YAXK@Z");
__declspec(dllimport) int worldGetAllPeds(int*,int) asm("?worldGetAllPeds@@YAHPEAHH@Z");
}
