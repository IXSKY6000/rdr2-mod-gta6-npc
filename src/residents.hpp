#pragma once
#include "behavior.hpp"

namespace frontier {
enum class Zone { Other, Leg, Arm, Torso };
constexpr Zone zone(int bone) {
    switch (bone) {
    // SKEL IDs, not model-dependent skeleton indices.
    case 6400: case 4186:   // knee fronts
    case 65478: case 6884:   // thighs
    case 55120: case 43312:  // calves
    case 45454: case 33646:  // feet
    case 53081: case 41273:  // toes
    case 11440: case 11456: case 18013: case 18029:
        return Zone::Leg;
    case 37873: case 46065: case 53675: case 54187: case 34606: case 22798:
        return Zone::Arm;
    case 56200: case 14410: case 14411: case 14412: case 14413:
    case 14414: case 14415: case 14416:
        return Zone::Torso;
    default: return Zone::Other;
    }
}
struct Resident {
    Ms down=0, hurt=0, painWait=0, talkWait=0;
    Ms confirmFall=0, externalWait=0, hitWait=0;
    bool wasWrithing=false;
    int health=0;
    bool hasHealth=false;
    unsigned cries=0;
    void tick(Ms elapsed) {
        down=decay(down,elapsed);
        externalWait=decay(externalWait,elapsed);
        hitWait=decay(hitWait,elapsed);
        hurt=decay(hurt,elapsed);
        painWait=decay(painWait,elapsed);
        talkWait=decay(talkWait,elapsed);
    }
    void wound(Zone part,Ms duration) {
        if (part==Zone::Leg) down=duration;
        Ms effect=part==Zone::Torso ? 10000 : part==Zone::Arm ? 4500 : 6500;
        if (effect>hurt) hurt=effect;
        cries=0;
    }
};
}
