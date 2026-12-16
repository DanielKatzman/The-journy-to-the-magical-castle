#include "Skill.h"
#include <stdexcept>

Skill::Skill(Element element, int damage, int magicCost)
    : damage(damage), magicCost(magicCost) {
    setElement(element);
    if (damage <= 0 || magicCost <= 0)
        throw std::invalid_argument("Skill damage and cost must be positive.");
}

Skill::Element Skill::getElement() const noexcept { return element; }
int Skill::getDamage() const noexcept { return damage; }
int Skill::getMagicCost() const noexcept { return magicCost; }

void Skill::setElement(Element newElement) {
    if (newElement != Element::WIND && newElement != Element::WATER &&
        newElement != Element::LIGHT)
        throw std::invalid_argument("Choose wind, water or light.");
    element = newElement;
}

int Skill::damageAgainst(Element weakness) const {
    return damage + (element == weakness ? WEAKNESS_BONUS : 0);
}
