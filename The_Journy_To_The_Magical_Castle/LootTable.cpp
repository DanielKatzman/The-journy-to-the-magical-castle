#include "LootTable.h"
#include "GameUtils.h"
#include "Potion.h"
#include "Sword.h"
#include <stdexcept>

namespace {
void deleteItems(Item** items, int count) noexcept {
    for (int i = 0; i < count; ++i)
        delete items[i];
    delete[] items;
}
}

LootTable::LootTable() noexcept : items(nullptr), remaining(0), capacity(0) {}

LootTable::LootTable(const LootTable& other) : LootTable() {
    copyItems(other);
}

LootTable& LootTable::operator=(const LootTable& other) {
    if (this != &other)
        copyItems(other);
    return *this;
}

LootTable::~LootTable() {
    clear();
}

void LootTable::clear() noexcept {
    deleteItems(items, remaining);
    items = nullptr;
    remaining = 0;
    capacity = 0;
}

void LootTable::copyItems(const LootTable& other) {
    // Keep the old table intact until every clone has succeeded.
    Item** copies = other.capacity ? new Item*[other.capacity]{} : nullptr;
    try {
        for (int i = 0; i < other.remaining; ++i)
            copies[i] = other.items[i]->clone();
    } catch (...) {
        deleteItems(copies, other.remaining);
        throw;
    }
    clear();
    items = copies;
    remaining = other.remaining;
    capacity = other.capacity;
}

void LootTable::generate() {
    Item** fresh = new Item*[INITIAL_ITEM_COUNT]{};
    try {
        for (int i = 0; i < INITIAL_ITEM_COUNT; i += 4) {
            fresh[i]     = new Sword(6, 5, 1);
            fresh[i + 1] = new Sword(7, 5, 2);
            fresh[i + 2] = new Potion(Potion::Effect::HEALTH, 12);
            fresh[i + 3] = new Potion(Potion::Effect::MAGIC, 6);
        }
    } catch (...) {
        deleteItems(fresh, INITIAL_ITEM_COUNT);
        throw;
    }
    clear();
    items = fresh;
    capacity = remaining = INITIAL_ITEM_COUNT;
}

int LootTable::getRemaining() const noexcept { return remaining; }
int LootTable::getCapacity() const noexcept { return capacity; }
bool LootTable::isEmpty() const noexcept { return remaining == 0; }

const Item& LootTable::getItem(int index) const {
    if (index < 0 || index >= remaining)
        throw std::out_of_range("Invalid loot index.");
    return *items[index];
}

Item* LootTable::takeRandom(int heroLevel) {
    int eligible[INITIAL_ITEM_COUNT];
    int count = 0;
    for (int i = 0; i < remaining; ++i) {
        if (items[i]->getMinimumLevel() <= heroLevel)
            eligible[count++] = i;
    }
    if (count == 0)
        return nullptr;

    // Transfer the actual item. The last item fills the gap in the array.
    int index = eligible[roll(0, count - 1)];
    Item* reward = items[index];
    --remaining;
    items[index] = items[remaining];
    items[remaining] = nullptr;
    return reward;
}
