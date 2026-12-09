#ifndef MAGIC_CASTLE_LOOT_TABLE_H
#define MAGIC_CASTLE_LOOT_TABLE_H

class Item;

// Owns actual remaining rewards, not reusable prototypes.
class LootTable {
public:
    static constexpr int INITIAL_ITEM_COUNT = 12;

private:
    Item** items; // Heterogeneous: Sword and Potion objects behind Item pointers.
    int remaining;
    int capacity;

    void copyItems(const LootTable& other);

public:
    LootTable() noexcept; // Empty until a new game calls generate.
    LootTable(const LootTable& other);
    LootTable& operator=(const LootTable& other);
    ~LootTable(); // Delete only remaining items, then the array.

    // Three basic swords, three advanced swords, three health potions and
    // three magic potions. Called for a new game, never on revival.
    void generate();
    void clear() noexcept;
    int getRemaining() const noexcept;
    int getCapacity() const noexcept;
    bool isEmpty() const noexcept;
    const Item& getItem(int index) const;

    // Uniformly choose an eligible item, remove it and transfer ownership.
    // Return nullptr if no remaining item meets the hero's level. No clone.
    Item* takeRandom(int heroLevel);
};

#endif // MAGIC_CASTLE_LOOT_TABLE_H
