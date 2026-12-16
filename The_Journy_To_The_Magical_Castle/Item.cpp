#include "Item.h"
#include <stdexcept>

Item::Item(int minimumLevel, int durability)
    : minimumLevel(minimumLevel), durability(durability) {
    if (minimumLevel < 1 || durability < 0)
        throw std::invalid_argument("Invalid item level or durability.");
}

int Item::getMinimumLevel() const noexcept { return minimumLevel; }
int Item::getDurability() const noexcept { return durability; }
bool Item::isUsable() const noexcept { return durability > 0; }

Item& Item::operator--() {
    if (isUsable())
        --durability;
    return *this;
}
