#ifndef MAGIC_CASTLE_CHARACTER_H
#define MAGIC_CASTLE_CHARACTER_H

#include <iosfwd>

// Common combat state. Human and Monster supply attack damage and output.
class Character {
private:
    int hitPoints;
    int maxHitPoints;
    int level;

protected:
    explicit Character(int maxHitPoints, int level = 1);
    void setLevel(int level);
    void restoreHealth() noexcept;

public:
    Character(const Character&) = delete;
    Character& operator=(const Character&) = delete;
    virtual ~Character() = default;

    int getHitPoints() const noexcept;
    int getMaxHitPoints() const noexcept;
    int getLevel() const noexcept;
    bool isAlive() const noexcept;

    void heal(int amount);                 // Clamp at maxHitPoints.
    void receiveDamage(int amount);        // Clamp at zero hit points.
    Character& operator-=(int damage);     // Delegates to receiveDamage.

    virtual int getAttackDamage() const = 0;
    virtual void write(std::ostream& out) const = 0;
};

std::ostream& operator<<(std::ostream& out, const Character& character);

#endif // MAGIC_CASTLE_CHARACTER_H
