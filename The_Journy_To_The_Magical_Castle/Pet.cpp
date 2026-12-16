#include "Pet.h"
#include "World.h"
#include <stdexcept>

Pet::Pet(World& world)
    : Interactable(world), bonusDamage(3), usedThisBattle(false), assistPending(false) {}

int Pet::getBonusDamage() const noexcept { return bonusDamage; }
bool Pet::hasAssistedThisBattle() const noexcept { return usedThisBattle; }
bool Pet::hasPendingAssist() const noexcept { return assistPending; }

void Pet::interact(Human& hero) {
    if (getWorld().getHero() != &hero)
        throw std::invalid_argument("This hero belongs to another game.");
    getWorld().recruitPet(*this);
}

void Pet::assist(Human& hero) {
    if (hero.getPet() != this || getWorld().getHero() != &hero ||
        !getWorld().isBattleActive())
        throw std::logic_error("Spark can only help its owner during battle.");
    if (usedThisBattle)
        throw std::logic_error("Spark has already helped in this battle.");
    usedThisBattle = true;
    assistPending = true;
}

int Pet::consumeAssistBonus() noexcept {
    if (!assistPending)
        return 0;
    assistPending = false;
    return bonusDamage;
}

void Pet::resetForBattle() noexcept {
    usedThisBattle = false;
    assistPending = false;
}
