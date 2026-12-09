#ifndef MAGIC_CASTLE_MONSTER_H
#define MAGIC_CASTLE_MONSTER_H

#include "Character.h"
#include "Interactable.h"
#include "Skill.h"

// Multiple inheritance: both a combat character and a world interaction.
class Monster : public Character, public Interactable {
public:
    enum class Type { MOUSE, KNIGHT, GENERAL, DARK_WIZARD };

private:
    Type type;
    int attackDamage;
    Skill::Element weakness;
    double experienceReward;
    bool rewardClaimed;

public:
    // World rolls health/damage. Weakness and experience follow the enemy type.
    Monster(World& world, Type type, int maxHitPoints, int attackDamage);

    Type getType() const noexcept;
    Skill::Element getWeakness() const noexcept;
    double getExperienceReward() const noexcept;
    bool hasRewardBeenClaimed() const noexcept;
    bool claimReward() noexcept; // Succeeds only once, and only after death.

    int getAttackDamage() const override;
    void write(std::ostream& out) const override;
    void interact(Human& hero) override; // Ask World to start this encounter.
};

#endif // MAGIC_CASTLE_MONSTER_H
