#ifndef MAGIC_CASTLE_HUMAN_H
#define MAGIC_CASTLE_HUMAN_H

#include "Character.h"
#include "Skill.h"

class Item;
class Sword;
class Potion;
class Pet;
class World;

class Human : public Character {
    friend class World; // Only the owning manager may transfer its wild Pet.
public:
    static constexpr int MAX_NAME_LENGTH = 40;
    static constexpr int MAX_POTIONS = 6;
    static constexpr int INITIAL_HIT_POINTS = 30;
    static constexpr int INITIAL_MAGIC = 10;
    static constexpr int EXPERIENCE_PER_LEVEL = 50;

private:
    char name[MAX_NAME_LENGTH + 1];
    int experience;
    int magic;
    int maxMagic;
    Sword* sword;       // Owns exactly one equipped sword after construction.
    Pet* pet;           // Owns a recruited pet, or nullptr if none joined.
    Skill skill;        // Containment by value.
    Potion** potions;   // Owns the array and its potionCount occupied entries.
    int potionCount;

    void clearPotions() noexcept;
    bool shouldReplaceSword(const Sword& replacement) const noexcept;
    int applyPetAssist(int damage) noexcept;
    void adoptPet(Pet& companion); // Takes ownership; World clears wildPet.

public:
    // Creates starting sword, potion array, health potion and magic potion.
    Human(const char* name, Skill::Element element);
    Human(const Human&) = delete;
    Human& operator=(const Human&) = delete;
    ~Human() override;

    const char* getName() const noexcept;
    void setName(const char* name);
    int getExperience() const noexcept;
    int getMagic() const noexcept;
    int getMaxMagic() const noexcept;
    const Skill& getSkill() const noexcept;
    const Sword& getSword() const noexcept;
    int getPotionCount() const noexcept;

    // Returned pointers are borrowed. The caller must not delete them.
    Pet* getPet() noexcept;
    const Pet* getPet() const noexcept;

    Human& operator+=(int experience);
    Potion& operator[](int index);
    const Potion& operator[](int index) const;

    // Consumes ownership of a non-null reward, even if discarded. Returns true
    // when equipped/stored, false if its level is too high, the sword is inferior
    // or the potion bag is full. Rejected rewards are deleted.
    bool receiveReward(Item* reward);

    bool canCastSkill() const noexcept;
    int getAttackDamage() const override; // Normal damage, without wear/assist.
    int normalAttackDamage();            // Wear sword and consume queued assist.
    int castSkill(Skill::Element weakness); // Spend magic and queued assist.
    void restoreMagic(int amount);
    bool drinkPotion(int index); // False if its target meter is already full.
    void revive(); // Restore health/magic, preserving progress and owned items.

    void write(std::ostream& out) const override;
    void writeInventory(std::ostream& out) const;
};

#endif // MAGIC_CASTLE_HUMAN_H
