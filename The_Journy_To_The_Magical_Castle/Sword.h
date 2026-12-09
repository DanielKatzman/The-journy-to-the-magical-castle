#ifndef MAGIC_CASTLE_SWORD_H
#define MAGIC_CASTLE_SWORD_H

#include "Item.h"

class Sword : public Item {
private:
    int bonusDamage;

public:
    explicit Sword(int bonusDamage = 5, int durability = 5,
                   int minimumLevel = 1);

    int getBonusDamage() const noexcept;
    Kind getKind() const override;
    Sword* clone() const override;
    void write(std::ostream& out) const override;
};

#endif // MAGIC_CASTLE_SWORD_H
