#include "Human.h"
#include "GameUtils.h"
#include "Pet.h"
#include "Potion.h"
#include "Sword.h"
#include <cctype>
#include <climits>
#include <cstring>
#include <ostream>
#include <stdexcept>

Human::Human(const char* name, Skill::Element element)
    : Character(INITIAL_HIT_POINTS), experience(0), magic(INITIAL_MAGIC),
      maxMagic(INITIAL_MAGIC), sword(nullptr), pet(nullptr), skill(element),
      potions(nullptr), potionCount(0) {
    setName(name);
    try {
        sword = new Sword();
        potions = new Potion*[MAX_POTIONS]{};
        potions[potionCount++] = new Potion(Potion::Effect::HEALTH, 12);
        potions[potionCount++] = new Potion(Potion::Effect::MAGIC, 6);
    } catch (...) {
        delete sword;
        clearPotions();
        throw;
    }
}

Human::~Human() {
    delete sword;
    delete pet;
    clearPotions();
}

void Human::clearPotions() noexcept {
    for (int i = 0; i < potionCount; ++i)
        delete potions[i];
    delete[] potions;
    potions = nullptr;
    potionCount = 0;
}

const char* Human::getName() const noexcept { return name; }
int Human::getExperience() const noexcept { return experience; }
int Human::getMagic() const noexcept { return magic; }
int Human::getMaxMagic() const noexcept { return maxMagic; }
const Skill& Human::getSkill() const noexcept { return skill; }
const Sword& Human::getSword() const noexcept { return *sword; }
int Human::getPotionCount() const noexcept { return potionCount; }
Pet* Human::getPet() noexcept { return pet; }
const Pet* Human::getPet() const noexcept { return pet; }

void Human::setName(const char* newName) {
    if (!newName || std::strlen(newName) > MAX_NAME_LENGTH)
        throw std::invalid_argument("Enter a name of up to 40 bytes.");

    bool hasText = false;
    for (int i = 0; newName[i] != '\0'; ++i) {
        if (!std::isspace(static_cast<unsigned char>(newName[i])))
            hasText = true;
    }
    if (!hasText)
        throw std::invalid_argument("The hero needs a name.");
    std::memmove(name, newName, std::strlen(newName) + 1);
}

Human& Human::operator+=(int amount) {
    if (amount < 0)
        throw std::invalid_argument("Invalid experience reward.");
    if (amount > INT_MAX - experience)
        throw std::overflow_error("Experience limit reached.");
    int total = experience + amount;
    int gainedLevels = total / EXPERIENCE_PER_LEVEL;
    if (gainedLevels > INT_MAX - getLevel())
        throw std::overflow_error("Level limit reached.");

    experience = total % EXPERIENCE_PER_LEVEL;
    if (gainedLevels > 0) {
        setLevel(getLevel() + gainedLevels);
        restoreHealth();
        magic = maxMagic;
    }
    return *this;
}

Potion& Human::operator[](int index) {
    if (index < 0 || index >= potionCount)
        throw std::out_of_range("Choose a potion listed in the bag.");
    return *potions[index];
}

const Potion& Human::operator[](int index) const {
    if (index < 0 || index >= potionCount)
        throw std::out_of_range("Choose a potion listed in the bag.");
    return *potions[index];
}

bool Human::shouldReplaceSword(const Sword& replacement) const noexcept {
    if (!sword->isUsable())
        return true;
    if (replacement.getBonusDamage() != sword->getBonusDamage())
        return replacement.getBonusDamage() > sword->getBonusDamage();
    return replacement.getDurability() > sword->getDurability();
}

bool Human::receiveReward(Item* reward) {
    if (!reward)
        throw std::invalid_argument("Missing reward.");
    if (reward->getMinimumLevel() > getLevel()) {
        delete reward;
        return false;
    }

    if (reward->getKind() == Item::Kind::SWORD) {
        Sword* replacement = static_cast<Sword*>(reward);
        if (shouldReplaceSword(*replacement)) {
            delete sword;
            sword = replacement;
            return true;
        }
    } else if (potionCount < MAX_POTIONS) {
        potions[potionCount++] = static_cast<Potion*>(reward);
        return true;
    }

    // A discarded drop has already left the world's loot table.
    delete reward;
    return false;
}

void Human::adoptPet(Pet& companion) {
    if (pet)
        throw std::logic_error("Cannot adopt this companion.");
    pet = &companion;
}

int Human::applyPetAssist(int damage) noexcept {
    return damage + (pet ? pet->consumeAssistBonus() : 0);
}

int Human::getAttackDamage() const {
    return 3 + (sword->isUsable() ? sword->getBonusDamage() : 0);
}

int Human::normalAttackDamage() {
    // The last point of durability still gives the full bonus.
    int damage = getAttackDamage();
    --(*sword);
    return applyPetAssist(damage);
}

bool Human::canCastSkill() const noexcept {
    return magic >= skill.getMagicCost();
}

int Human::castSkill(Skill::Element weakness) {
    if (!canCastSkill())
        throw std::logic_error("Not enough MP. Try a normal attack or a magic potion.");
    magic -= skill.getMagicCost();
    return applyPetAssist(skill.damageAgainst(weakness));
}

void Human::restoreMagic(int amount) {
    if (amount < 0)
        throw std::invalid_argument("Magic restoration cannot be negative.");
    int missing = maxMagic - magic;
    magic += amount < missing ? amount : missing;
}

bool Human::drinkPotion(int index) {
    Potion& potion = (*this)[index];
    if (!potion.canUseOn(*this))
        return false;

    potion.consume(*this);
    delete potions[index];
    for (int i = index + 1; i < potionCount; ++i)
        potions[i - 1] = potions[i];
    potions[--potionCount] = nullptr;
    return true;
}

void Human::revive() {
    restoreHealth();
    magic = maxMagic;
    if (pet)
        pet->resetForBattle();
}

void Human::write(std::ostream& out) const {
    out << name << " | Level " << getLevel()
        << " | XP " << experience << '/' << EXPERIENCE_PER_LEVEL
        << " | HP " << getHitPoints() << '/' << getMaxHitPoints()
        << " | MP " << magic << '/' << maxMagic
        << "\nAttack " << getAttackDamage() << " | " << elementName(skill.getElement())
        << " spell " << skill.getDamage() << " damage (" << skill.getMagicCost()
        << " MP, +" << Skill::WEAKNESS_BONUS << " against a weakness)"
        << "\nCompanion: " << (pet ? "Spark the Firefly" : "none");
    if (pet && pet->hasPendingAssist())
        out << " (+" << pet->getBonusDamage() << " on the next attack)";
    else if (pet && pet->hasAssistedThisBattle())
        out << " (already helped)";
}

void Human::writeInventory(std::ostream& out) const {
    sword->write(out);
    out << "\nPotions " << potionCount << '/' << MAX_POTIONS << '\n';
    for (int i = 0; i < potionCount; ++i) {
        out << "  " << i + 1 << ". ";
        (*this)[i].write(out);
        out << '\n';
    }
}
