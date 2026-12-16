#include "Monster.h"
#include "GameUtils.h"
#include "World.h"
#include <ostream>
#include <stdexcept>

Monster::Monster(World& world, Type type, int maxHitPoints, int attackDamage)
    : Character(maxHitPoints), Interactable(world), type(type),
      attackDamage(attackDamage), rewardClaimed(false) {
    if (attackDamage < 0)
        throw std::invalid_argument("Attack damage cannot be negative.");

    switch (type) {
    case Type::MOUSE:
        weakness = Skill::Element::WIND;
        experienceReward = 20;
        break;
    case Type::KNIGHT:
        weakness = Skill::Element::WATER;
        experienceReward = 30;
        break;
    case Type::GENERAL:
        weakness = Skill::Element::WATER;
        experienceReward = 40;
        break;
    case Type::DARK_WIZARD:
        weakness = Skill::Element::LIGHT;
        experienceReward = 50;
        break;
    default:
        throw std::invalid_argument("Unknown monster type.");
    }
}

Monster::Type Monster::getType() const noexcept { return type; }
Skill::Element Monster::getWeakness() const noexcept { return weakness; }
double Monster::getExperienceReward() const noexcept { return experienceReward; }
bool Monster::hasRewardBeenClaimed() const noexcept { return rewardClaimed; }
int Monster::getAttackDamage() const { return attackDamage; }

bool Monster::claimReward() noexcept {
    if (isAlive() || rewardClaimed)
        return false;
    rewardClaimed = true;
    return true;
}

void Monster::write(std::ostream& out) const {
    switch (type) {
    case Type::MOUSE:       out << "Forest Mouse"; break;
    case Type::KNIGHT:      out << "Earth Knight"; break;
    case Type::GENERAL:     out << "Earth General"; break;
    case Type::DARK_WIZARD: out << "Dark Wizard"; break;
    }
    out << " | HP " << getHitPoints() << '/' << getMaxHitPoints()
        << " | Attack " << getAttackDamage()
        << " | Weakness " << elementName(weakness);
}

void Monster::interact(Human& hero) {
    if (getWorld().getHero() != &hero)
        throw std::invalid_argument("This hero belongs to another game.");
    getWorld().startBattle(*this);
}
