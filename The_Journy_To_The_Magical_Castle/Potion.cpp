#include "Potion.h"
#include "Human.h"
#include <ostream>
#include <stdexcept>

Potion::Potion(Effect effect, int amount, int minimumLevel)
    : Item(minimumLevel, 1), effect(effect), amount(amount) {
    if ((effect != Effect::HEALTH && effect != Effect::MAGIC) || amount <= 0)
        throw std::invalid_argument("Invalid potion effect or amount.");
}

Potion::Effect Potion::getEffect() const noexcept { return effect; }
int Potion::getAmount() const noexcept { return amount; }
Item::Kind Potion::getKind() const { return Kind::POTION; }
Potion* Potion::clone() const { return new Potion(*this); }

bool Potion::canUseOn(const Human& hero) const noexcept {
    if (!isUsable() || hero.getLevel() < getMinimumLevel())
        return false;
    if (effect == Effect::HEALTH)
        return hero.getHitPoints() < hero.getMaxHitPoints();
    return hero.getMagic() < hero.getMaxMagic();
}

void Potion::consume(Human& hero) {
    if (!canUseOn(hero))
        throw std::logic_error("This potion cannot be used right now.");
    if (effect == Effect::HEALTH)
        hero.heal(amount);
    else
        hero.restoreMagic(amount);
    --(*this);
}

void Potion::write(std::ostream& out) const {
    out << (effect == Effect::HEALTH ? "Health potion +" : "Magic potion +")
        << amount << (effect == Effect::HEALTH ? " HP" : " MP");
}
