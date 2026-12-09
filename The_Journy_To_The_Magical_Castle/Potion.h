#ifndef MAGIC_CASTLE_POTION_H
#define MAGIC_CASTLE_POTION_H

#include "Item.h"

class Human;

class Potion : public Item {
public:
    enum class Effect { HEALTH, MAGIC };

private:
    Effect effect;
    int amount;

public:
    // Every newly constructed potion has one use (durability = 1).
    Potion(Effect effect, int amount, int minimumLevel = 1);

    Effect getEffect() const noexcept;
    int getAmount() const noexcept;
    bool canUseOn(const Human& hero) const noexcept;
    void consume(Human& hero); // Apply effect and spend the single use.

    Kind getKind() const override;
    Potion* clone() const override;
    void write(std::ostream& out) const override;
};

#endif // MAGIC_CASTLE_POTION_H
