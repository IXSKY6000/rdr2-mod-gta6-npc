#pragma once
#include "behavior.hpp"
#include <stdint.h>

namespace rdr {
inline Word pack(int i) { return static_cast<uint32_t>(i); }
inline Word pack(float f) { return __builtin_bit_cast(uint32_t, f); }
template<class T> inline Word pack(T* p) { return reinterpret_cast<Word>(p); }
template<class... Args> Word* invoke(Word hash, Args... args) {
    nativeInit(hash);
    (nativePush64(pack(args)), ...);
    return nativeCall();
}
inline float asFloat(Word w) { return __builtin_bit_cast(float, uint32_t(w)); }
inline frontier::Vec coords(int ped) {
    auto p=invoke(0xA86D5F069399F44D,ped,1,1);
    return {asFloat(p[0]),asFloat(p[1]),asFloat(p[2])};
}
inline bool IS_ANY_SPEECH_PLAYING(int ped) {
    return static_cast<int>(*invoke(0x729072355FA39EC9, ped));
}
inline bool IS_SCREEN_FADED_OUT() {
    return static_cast<int>(*invoke(0xF5472C80DF2FF847));
}
inline bool IS_CINEMATIC_CAM_RENDERING() {
    return static_cast<int>(*invoke(0xBF7C780731AADBF8));
}
inline bool DOES_ENTITY_EXIST(int entity) {
    return static_cast<int>(*invoke(0xD42BD6EB2E0F1677, entity));
}
inline bool HAS_ENTITY_CLEAR_LOS_TO_ENTITY(int entity1, int entity2, int traceType) {
    return static_cast<int>(*invoke(0xFCDFF7B72D23A1AC, entity1, entity2, traceType));
}
inline unsigned GET_ENTITY_MODEL(int entity) {
    return static_cast<int>(*invoke(0xDA76A9F39210D365, entity));
}
inline bool IS_ENTITY_A_MISSION_ENTITY(int entity) {
    return static_cast<int>(*invoke(0x138190F64DB4BBD1, entity));
}
inline bool IS_ENTITY_DEAD(int entity) {
    return static_cast<int>(*invoke(0x7D5B1F88E7504BBA, entity));
}
inline bool IS_ENTITY_ON_FIRE(int entity) {
    return static_cast<int>(*invoke(0x1BD7C371CE257C3E, entity));
}
inline bool IS_PAUSE_MENU_ACTIVE() {
    return static_cast<int>(*invoke(0x535384D6067BA42E));
}
inline bool GET_MISSION_FLAG() {
    return static_cast<int>(*invoke(0xB15CD1CF58771DE1));
}
inline int GET_GAME_TIMER() {
    return static_cast<int>(*invoke(0x4F67E8ECA7D3F667));
}
inline bool NETWORK_IS_GAME_IN_PROGRESS() {
    return static_cast<int>(*invoke(0x10FAB35428CCC9D7));
}
inline bool NETWORK_IS_SESSION_STARTED() {
    return static_cast<int>(*invoke(0x9DE624D2FC4B603F));
}
inline bool IS_PED_IN_ANY_VEHICLE(int ped, int atGetIn) {
    return static_cast<int>(*invoke(0x997ABD671D25CA0B, ped, atGetIn));
}
inline bool IS_PED_INJURED(int ped) {
    return static_cast<int>(*invoke(0x84A2DD9AC37C35C1, ped));
}
inline bool IS_PED_DEAD_OR_DYING(int ped, int p1) {
    return static_cast<int>(*invoke(0x3317DEDB88C95038, ped, p1));
}
inline bool IS_PED_A_PLAYER(int ped) {
    return static_cast<int>(*invoke(0x12534C348C6CB68B, ped));
}
inline bool IS_PED_IN_MELEE_COMBAT(int ped) {
    return static_cast<int>(*invoke(0x4E209B2C1EAD5159, ped));
}
inline bool IS_PED_SITTING(int ped) {
    return static_cast<int>(*invoke(0x84D0BF2B21862059, ped));
}
inline bool IS_PED_SHOOTING(int ped) {
    return static_cast<int>(*invoke(0x34616828CD07F1A1, ped));
}
inline bool IS_PED_ON_MOUNT(int ped) {
    return static_cast<int>(*invoke(0x460BC76A0E10655E, ped));
}
inline bool IS_PED_ON_FOOT(int ped) {
    return static_cast<int>(*invoke(0x01FEE67DB37F59B2, ped));
}
inline bool IS_PED_FALLING(int ped) {
    return static_cast<int>(*invoke(0xFB92A102F1C4DFA3, ped));
}
inline bool IS_PED_IN_COMBAT(int ped, int target) {
    return static_cast<int>(*invoke(0x4859F1FC66A6278E, ped, target));
}
inline bool IS_PED_FLEEING(int ped) {
    return static_cast<int>(*invoke(0xBBCCE00B381F8482, ped));
}
inline bool IS_PED_IN_COVER(int ped, int p1, int p2) {
    return static_cast<int>(*invoke(0x60DFD0691A170B88, ped, p1, p2));
}
inline bool IS_PED_IN_GROUP(int ped) {
    return static_cast<int>(*invoke(0x5891CAC5D4ACFF74, ped));
}
inline bool GET_IS_PED_RESPONDING_TO_POSITIVE_INTERACTION(int ped, int player) {
    return static_cast<int>(*invoke(0x9337183FDA2E9035, ped, player));
}
inline bool GET_IS_PED_RESPONDING_TO_NEGATIVE_INTERACTION(int ped, int player) {
    return static_cast<int>(*invoke(0xA454D234E45BB6E5, ped, player));
}
inline bool GET_IS_PED_BEING_ROBBED(int ped, int player, int trueUntilPlayerPocketsItem) {
    return static_cast<int>(*invoke(0xE33F98BD76490ABC, ped, player, trueUntilPlayerPocketsItem));
}
inline bool IS_PED_SWIMMING(int ped) {
    return static_cast<int>(*invoke(0x9DE327631295B4C2, ped));
}
inline bool IS_PED_RAGDOLL(int ped) {
    return static_cast<int>(*invoke(0x47E4E977581C5B55, ped));
}
inline bool IS_PED_USING_ANY_SCENARIO(int ped) {
    return static_cast<int>(*invoke(0x57AB4A3080F85143, ped));
}
inline bool IS_PED_COWERING(int ped) {
    return static_cast<int>(*invoke(0xB086C8C0F5701D14, ped));
}
inline bool IS_PED_HOGTIED(int ped) {
    return static_cast<int>(*invoke(0x3AA24CCC0D451379, ped));
}
inline bool IS_PED_CARRYING_SOMETHING(int ped) {
    return static_cast<int>(*invoke(0xA911EE21EDF69DAF, ped));
}
inline bool IS_PED_LASSOED(int ped) {
    return static_cast<int>(*invoke(0x9682F850056C9ADE, ped));
}
inline bool IS_PED_INCAPACITATED(int ped) {
    return static_cast<int>(*invoke(0xB655DB7582AEC805, ped));
}
inline bool GET_PED_HAS_INTERACTED_WITH_PLAYER(int targetPed, int player, int flag, int durationMs) {
    return static_cast<int>(*invoke(0x947E43F544B6AB34, targetPed, player, flag, durationMs));
}
inline bool IS_PLAYER_PLAYING(int player) {
    return static_cast<int>(*invoke(0xBFFB35986CAAE58C, player));
}
inline bool IS_PLAYER_FREE_AIMING_AT_ENTITY(int player, int entity) {
    return static_cast<int>(*invoke(0x8C67C11C68713D25, player, entity));
}
inline bool IS_PLAYER_CONTROL_ON(int player) {
    return static_cast<int>(*invoke(0x7964097FCE4C244B, player));
}
inline int PLAYER_ID() {
    return static_cast<int>(*invoke(0x217E9DC48139933D));
}
inline int PLAYER_PED_ID() {
    return static_cast<int>(*invoke(0x096275889B8E0EE0));
}
inline void TASK_HANDS_UP(int ped, int duration, int facingPed, int timeToFacePed, int flags) {
    invoke(0xF2EAB31979A7F910, ped, duration, facingPed, timeToFacePed, flags);
}
inline void TASK_SMART_FLEE_PED(int ped, int fleeFromTarget, float fleeDistance, int fleeTime, int fleeType, float fleeSpeed, int targetPed) {
    invoke(0x22B0D0E37CCB840D, ped, fleeFromTarget, fleeDistance, fleeTime, fleeType, fleeSpeed, targetPed);
}
inline void TASK_LOOK_AT_ENTITY(int ped, int lookAtTarget, int duration, int p3, int p4, int p5) {
    invoke(0x69F4BE8C8CC4796C, ped, lookAtTarget, duration, p3, p4, p5);
}
inline bool IS_PED_GETTING_UP(int ped) {
    return static_cast<int>(*invoke(0x2A74E1D5F2F00EEC, ped));
}
inline bool IS_PED_ARMED(int ped, int flags) {
    return static_cast<int>(*invoke(0xCB690F680A3EA971, ped, flags));
}
}

namespace rdr {
// Native ABI uses one eight-byte slot per member, including 32-bit fields.
struct Speech {
    const char* name;
    const char* voice=nullptr; // use this resident's voice
    alignas(8) int variation=0;
    alignas(8) unsigned params=0x3CA9FB81; // SPEECH_PARAMS_STANDARD
    alignas(8) int listener=0;
    alignas(8) int network=0;
    alignas(8) int v7=1;
    alignas(8) int v8=1;
};
static_assert(sizeof(Speech)==64);
inline bool speak(int p,int listener,const char* name) {
    Speech s{name};
    s.listener=listener;
    return int(*invoke(0x8E04FEDD28D42462,p,&s));
}
inline void pain(int p) { invoke(0xBC9AE166038A5CEC,p,0,1.f,0,0); }
inline bool inConversation(int p) { return int(*invoke(0x54B187F111D9C6F8,p,0)); }
inline bool speechDisabled(int p) { return int(*invoke(0x932C2D096A2C3FFF,p)); }
inline bool writhing(int p) { return int(*invoke(0xDEB6D52126E7D640,p)); }
inline int lastBone(int p) {
    alignas(8) int out[2]{};
    return int(*invoke(0xD75960F6BD9EA49C,p,out)) ? out[0] : 0;
}
inline bool inWater(int p) { return int(*invoke(0xDDE5C125AC446723,p)); }
inline bool fall(int p,int duration) {
    if (!int(*invoke(0x128F79EDCECE4FD5,p))) return false;
    return int(*invoke(0xAE99FB955581844A,p,duration,duration,0,0,1,0));
}
}

namespace rdr {
inline bool human(int p) { return int(*invoke(0xB980061DA992779D,p)); }
inline bool childPed(int p) { return int(*invoke(0x137772000DAF42C5,p)); }
inline int pedGroup(int p) { return int(*invoke(0xF162E133B4E7A675,p)); }
inline int health(int p) { return int(*invoke(0x82368787EA73C0F7,p)); }
inline bool damagedBy(int p,int hero) {
    int attacker=int(*invoke(0xAF72EC7E1B54539B,p));
    if (attacker) return attacker==hero;
    return int(*invoke(0x7B6E7BEC1143AC86,p,hero,1,1));
}
inline int aiEvents() { return int(*invoke(0x5CE8DE5909565748,0)); }
inline int gunVictim(int index,int hero) {
    if (int(*invoke(0xA85E614430EFF816,0,index))!=0x18010D37) return 0;
    // EVENT_ENTITY_DAMAGED. The first slots are victim, attacker and weapon.
    Word event[9]{};
    if (!int(*invoke(0x57EC5FA4D4D6AFCA,0,index,event,9))) return 0;
    int victim=int(event[0]);
    if (int(event[1])!=hero || !victim || victim==hero ||
        !int(*invoke(0x705BE297EEBDB95D,int(event[2]))) ||
        !DOES_ENTITY_EXIST(victim) || !int(*invoke(0xCF8176912DDA4EA5,victim))) return 0;
    return victim;
}
}
