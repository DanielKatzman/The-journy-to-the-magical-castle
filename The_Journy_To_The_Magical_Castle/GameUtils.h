#ifndef MAGIC_CASTLE_GAME_UTILS_H
#define MAGIC_CASTLE_GAME_UTILS_H

#include "Skill.h"
#include <cstdlib>

// All callers use small inclusive ranges. Reject the incomplete last bucket
// so every possible result has exactly the same number of random values.
inline int roll(int low, int high) {
    const int count = high - low + 1;
    const int bucket = RAND_MAX / count;
    int value;
    do {
        value = std::rand();
    } while (value >= bucket * count);
    return low + value / bucket;
}

inline const char* elementName(Skill::Element element) {
    switch (element) {
    case Skill::Element::WIND:  return "Wind";
    case Skill::Element::WATER: return "Water";
    case Skill::Element::LIGHT: return "Light";
    }
    return "Unknown";
}

#endif // MAGIC_CASTLE_GAME_UTILS_H
