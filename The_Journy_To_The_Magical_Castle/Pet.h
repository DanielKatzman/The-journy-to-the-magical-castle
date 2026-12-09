#ifndef MAGIC_CASTLE_PET_H
#define MAGIC_CASTLE_PET_H

#include "Interactable.h"

// Owned by World before recruitment, and by Human after recruitment.
class Pet : public Interactable {
private:
    int bonusDamage;
    bool usedThisBattle;
    bool assistPending;

public:
    explicit Pet(World& world);

    int getBonusDamage() const noexcept;
    bool hasAssistedThisBattle() const noexcept;
    bool hasPendingAssist() const noexcept;

    void interact(Human& hero) override; // Ask World to recruit this Pet.
    void assist(Human& hero);           // Queue +3 for its owner's next attack.
    int consumeAssistBonus() noexcept;  // Return pending bonus once, else zero.
    void resetForBattle() noexcept;     // Clear both flags at battle boundaries.
};

#endif // MAGIC_CASTLE_PET_H
