#ifndef MAGIC_CASTLE_ITEM_H
#define MAGIC_CASTLE_ITEM_H

#include <iosfwd>

// Base of the two item types: Sword and Potion.
class Item {
public:
    enum class Kind { SWORD, POTION };

private:
    int minimumLevel;
    int durability;

protected:
    Item(int minimumLevel, int durability);
    Item(const Item&) = default;
    Item& operator=(const Item&) = default;

public:
    virtual ~Item() = default;

    int getMinimumLevel() const noexcept;
    int getDurability() const noexcept;
    bool isUsable() const noexcept;
    Item& operator--(); // Prefix: reduce durability without going below zero.

    virtual Kind getKind() const = 0;
    virtual Item* clone() const = 0; // Caller owns the new object.
    virtual void write(std::ostream& out) const = 0;
};

#endif // MAGIC_CASTLE_ITEM_H
