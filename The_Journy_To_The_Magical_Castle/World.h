#ifndef MAGIC_CASTLE_WORLD_H
#define MAGIC_CASTLE_WORLD_H

#include <iosfwd>
#include "Human.h"
#include "LootTable.h"
#include "Monster.h"

class Interactable;
class Pet;

// Main manager. Owns entities, coordinates turns, rewards and progression.
class World {
public:
    enum class Area { FOREST, HILLS, CASTLE };
    enum class Encounter { NONE, FOREST, KNIGHTS, GENERAL, CASTLE };
    enum class Action { NORMAL_ATTACK = 1, CAST_SKILL = 2 };
    // A single attack can award at most one item. main displays this result.
    enum class RewardOutcome {
        NONE, NO_ELIGIBLE_ITEM, SWORD_EQUIPPED, POTION_ADDED,
        SWORD_DISCARDED, POTION_BAG_FULL
    };

    static constexpr int AREA_COUNT = 3;
    static constexpr int MONSTER_COUNT = 6;

private:
    Human* hero;        // Owned, nullptr before newGame. Revive the same Human.
    Monster** monsters; // Owns the array and its monsterCount Monster objects.
    int monsterCount;
    Pet* wildPet;       // Owned only until transferred to Human::pet.
    LootTable lootTable; // Containment by value.

    Area currentArea;
    bool areaCleared[AREA_COUNT];
    bool generalDefeated;
    bool castleEntered;
    bool petLotteryDone;
    bool won;
    Encounter activeEncounter;
    int firstTargetIndex;
    int targetCount;

    void requireGame() const;
    void requirePlayable() const;
    void resetBattle() noexcept;
    void clearGame() noexcept;
    void clearMonsters() noexcept;
    void createMonsters();
    Monster* createMonster(Monster::Type type);
    int firstAvailableMonster() const;
    Interactable& interactionAt(int index);
    Monster& targetAt(int index);
    bool canStartEncounter(Encounter encounter) const;
    void prepareEncounter(Encounter encounter);
    RewardOutcome onMonsterDefeated(Monster& monster);
    void performEnemyTurn();
    void finishEncounter();
    void reviveHero(); // Keep lootTable, equipment, experience and recruited pet.

public:
    World(); // No active game until newGame is called.
    // Entity World& members require a stable manager address.
    World(const World&) = delete;
    World& operator=(const World&) = delete;
    ~World();

    bool hasGame() const noexcept;
    bool hasWon() const noexcept;
    bool hasEnteredCastle() const noexcept;
    bool isGeneralDefeated() const noexcept;
    bool isBattleActive() const noexcept;
    Area getCurrentArea() const noexcept;
    bool isAreaUnlocked(Area area) const;
    Encounter getActiveEncounter() const noexcept;
    int getInteractionCount() const;
    int getTargetCount() const noexcept;
    const Monster& getTarget(int index) const;
    const Human* getHero() const noexcept; // Borrowed, possibly nullptr.
    const LootTable& getLootTable() const noexcept;

    // Index parameters are zero-based and checked before changing game state.
    void newGame(const char* heroName, Skill::Element element);
    void chooseArea(Area area); // Outside battle, and only if unlocked.
    void interactWith(int index); // Dispatch through Interactable::interact.

    // Called by Monster::interact and Pet::interact, respectively. Reject
    // entities not owned by this World and actions invalid for the game state.
    void startBattle(Monster& monster);
    void recruitPet(Pet& companion);

    RewardOutcome performTurn(Action action, int targetIndex);
    bool drinkPotion(int index); // Enemy response only if a potion was consumed.
    void requestPetAssist();     // Once per battle, without consuming a turn.

    // Only these explicit display methods write output. State-changing methods
    // return results; main handles input, narrative and action messages.
    void writeStatus(std::ostream& out) const;
    void writeInventory(std::ostream& out) const;
    void writeAreas(std::ostream& out) const;
    void writeInteractions(std::ostream& out) const;
    void writeTargets(std::ostream& out) const;
};

#endif // MAGIC_CASTLE_WORLD_H
