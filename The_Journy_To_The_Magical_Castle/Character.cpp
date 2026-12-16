#include "Character.h"
#include <ostream>
#include <stdexcept>

Character::Character(int maxHitPoints, int level)
    : hitPoints(maxHitPoints), maxHitPoints(maxHitPoints), level(level) {
    if (maxHitPoints <= 0 || level <= 0)
        throw std::invalid_argument("Health and level must be positive.");
}

int Character::getHitPoints() const noexcept { return hitPoints; }
int Character::getMaxHitPoints() const noexcept { return maxHitPoints; }
int Character::getLevel() const noexcept { return level; }
bool Character::isAlive() const noexcept { return hitPoints > 0; }

void Character::setLevel(int newLevel) {
    if (newLevel < 1)
        throw std::invalid_argument("Level must be positive.");
    level = newLevel;
}

void Character::restoreHealth() noexcept {
    hitPoints = maxHitPoints;
}

void Character::heal(int amount) {
    if (amount < 0)
        throw std::invalid_argument("Healing cannot be negative.");
    int missing = maxHitPoints - hitPoints;
    hitPoints += amount < missing ? amount : missing;
}

void Character::receiveDamage(int amount) {
    if (amount < 0)
        throw std::invalid_argument("Damage cannot be negative.");
    hitPoints = amount >= hitPoints ? 0 : hitPoints - amount;
}

Character& Character::operator-=(int damage) {
    receiveDamage(damage);
    return *this;
}

std::ostream& operator<<(std::ostream& out, const Character& character) {
    character.write(out);
    return out;
}
