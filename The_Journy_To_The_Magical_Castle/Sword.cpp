#include "Sword.h"
#include <ostream>
#include <stdexcept>

Sword::Sword(int bonusDamage, int durability, int minimumLevel)
    : Item(minimumLevel, durability), bonusDamage(bonusDamage) {
    if (bonusDamage < 0)
        throw std::invalid_argument("Sword bonus cannot be negative.");
}

int Sword::getBonusDamage() const noexcept { return bonusDamage; }
Item::Kind Sword::getKind() const { return Kind::SWORD; }
Sword* Sword::clone() const { return new Sword(*this); }

void Sword::write(std::ostream& out) const {
    out << "Sword +" << bonusDamage << " damage, durability " << getDurability();
    if (!isUsable())
        out << " (broken, no bonus)";
}
