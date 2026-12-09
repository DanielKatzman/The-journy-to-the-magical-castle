#ifndef MAGIC_CASTLE_SKILL_H
#define MAGIC_CASTLE_SKILL_H

// A value owned by Human, rather than a separate magic-user base class.
class Skill {
public:
    enum class Element { WIND, WATER, LIGHT };

    static constexpr int BASE_DAMAGE = 6;
    static constexpr int MAGIC_COST = 3;
    static constexpr int WEAKNESS_BONUS = 3;

private:
    Element element;
    int damage;
    int magicCost;

public:
    explicit Skill(Element element, int damage = BASE_DAMAGE,
                   int magicCost = MAGIC_COST);

    Element getElement() const noexcept;
    int getDamage() const noexcept;
    int getMagicCost() const noexcept;
    void setElement(Element element);
    int damageAgainst(Element weakness) const;
};

#endif // MAGIC_CASTLE_SKILL_H
