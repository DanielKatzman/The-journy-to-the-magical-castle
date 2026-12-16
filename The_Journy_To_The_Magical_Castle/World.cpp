#include "World.h"
#include "GameUtils.h"
#include "Pet.h"
#include "Potion.h"
#include "Sword.h"
#include <ostream>
#include <stdexcept>

namespace {
// A battle uses one contiguous range in the world's six monster slots.
constexpr int MOUSE = 0;
constexpr int FIRST_KNIGHT = 1;
constexpr int KNIGHT_COUNT = 3;
constexpr int GENERAL = FIRST_KNIGHT + KNIGHT_COUNT;
constexpr int WIZARD = GENERAL + 1;
constexpr int SHORTCUT_DAMAGE = 8;

constexpr int FOREST = static_cast<int>(World::Area::FOREST);
constexpr int HILLS = static_cast<int>(World::Area::HILLS);
constexpr int CASTLE = static_cast<int>(World::Area::CASTLE);
const char* const AREA_NAMES[] = {"Dark Forest", "Hills of Light", "Magical Castle"};
}

World::World()
    : hero(nullptr), monsters(nullptr), monsterCount(0), wildPet(nullptr),
      currentArea(Area::FOREST), areaCleared{}, generalDefeated(false),
      castleEntered(false), petLotteryDone(false), won(false),
      activeEncounter(Encounter::NONE), firstTargetIndex(0), targetCount(0) {}

World::World(std::ostream& out) : World() {
    events = &out;
}

World::~World() {
    clearGame();
}

bool World::hasGame() const noexcept { return hero != nullptr; }
bool World::hasWon() const noexcept { return won; }
bool World::isBattleActive() const noexcept { return activeEncounter != Encounter::NONE; }
World::Area World::getCurrentArea() const noexcept { return currentArea; }
World::Encounter World::getActiveEncounter() const noexcept { return activeEncounter; }
int World::getTargetCount() const noexcept { return targetCount; }
const Human* World::getHero() const noexcept { return hero; }
const LootTable& World::getLootTable() const noexcept { return lootTable; }

void World::requireGame() const {
    if (!hasGame())
        throw std::logic_error("Start a new game first (1).");
}

void World::requirePlayable() const {
    requireGame();
    if (won)
        throw std::logic_error("The story is over. View status or equipment, start again or exit.");
}

void World::resetBattle() noexcept {
    activeEncounter = Encounter::NONE;
    firstTargetIndex = targetCount = 0;
    if (hero && hero->getPet())
        hero->getPet()->resetForBattle();
}

void World::clearMonsters() noexcept {
    for (int i = 0; i < monsterCount; ++i)
        delete monsters[i];
    delete[] monsters;
    monsters = nullptr;
    monsterCount = 0;
}

void World::clearGame() noexcept {
    resetBattle();
    clearMonsters();
    delete wildPet;
    wildPet = nullptr;
    delete hero;
    hero = nullptr;
    lootTable.clear();
    currentArea = Area::FOREST;
    for (int i = 0; i < AREA_COUNT; ++i)
        areaCleared[i] = false;
    generalDefeated = castleEntered = petLotteryDone = won = false;
}

void World::newGame(const char* heroName, Skill::Element element) {
    // Validate the new hero before discarding a game on a bad name or element.
    Human* nextHero = new Human(heroName, element);
    clearGame();
    hero = nextHero;
    try {
        createMonsters();
        lootTable.generate();
    } catch (...) {
        clearGame();
        throw;
    }
    if (events) {
        *events << "\nThe Dark Wizard has put the princess into a magical sleep.\n"
                << "The king gives you the Resurrection Stone. Find the All-Knowing Monk\n"
                << "and bring back the potion that can break the spell.\n"
                << "You enter the Dark Forest. A Forest Mouse blocks the path.\n";
    }
}

Monster* World::createMonster(Monster::Type type) {
    using Type = Monster::Type;
    int hp, damage;
    switch (type) {
    case Type::MOUSE:
        hp = roll(4, 10);
        damage = roll(1, 3);
        break;
    case Type::KNIGHT:
        hp = roll(10, 21);
        damage = roll(2, 4);
        break;
    case Type::GENERAL:
        hp = roll(18, 24);
        damage = roll(3, 5);
        break;
    case Type::DARK_WIZARD:
        hp = roll(21, 30);
        damage = roll(4, 6);
        break;
    default:
        throw std::invalid_argument("Unknown enemy.");
    }
    Monster* monster = new Monster(*this, type, hp, damage);
    if (type == Type::DARK_WIZARD && generalDefeated)
        *monster -= SHORTCUT_DAMAGE; // A fresh wizard after revival.
    return monster;
}

void World::createMonsters() {
    monsters = new Monster*[MONSTER_COUNT]{};
    monsterCount = MONSTER_COUNT;
    monsters[MOUSE] = createMonster(Monster::Type::MOUSE);
    for (int i = 0; i < KNIGHT_COUNT; ++i)
        monsters[FIRST_KNIGHT + i] = createMonster(Monster::Type::KNIGHT);
    monsters[GENERAL] = createMonster(Monster::Type::GENERAL);
    monsters[WIZARD] = createMonster(Monster::Type::DARK_WIZARD);
}

bool World::isAreaUnlocked(Area area) const {
    if (!hasGame())
        return false;
    switch (area) {
    case Area::FOREST: return true;
    case Area::HILLS:  return areaCleared[FOREST];
    case Area::CASTLE: return areaCleared[HILLS];
    }
    return false;
}

void World::chooseArea(Area area) {
    requirePlayable();
    if (isBattleActive())
        throw std::logic_error("Finish this battle before travelling.");
    if (!isAreaUnlocked(area))
        throw std::invalid_argument("Choose an unlocked area.");

    currentArea = area;
    if (events)
        *events << "Area: " << AREA_NAMES[static_cast<int>(area)] << '\n';
    if (area == Area::CASTLE && !castleEntered) {
        castleEntered = true;
        if (events) {
            *events << (generalDefeated ? "You take the shortcut.\n" : "You take the long road.\n")
                    << "\"Where is the Monk?\" you call. A figure steps out of the smoke.\n"
                    << "\"The Monk was a disguise! I am the Dark Wizard. I cursed the princess,\n"
                    << "and you followed me straight into my castle!\"\n";
        }
    }
}

bool World::canStartEncounter(Encounter encounter) const {
    if (!hasGame() || won || isBattleActive())
        return false;
    switch (encounter) {
    case Encounter::FOREST:
        return currentArea == Area::FOREST && !areaCleared[FOREST];
    case Encounter::KNIGHTS:
        return currentArea == Area::HILLS && !areaCleared[HILLS];
    case Encounter::GENERAL:
        return currentArea == Area::HILLS && areaCleared[HILLS] &&
               !generalDefeated && !castleEntered;
    case Encounter::CASTLE:
        return currentArea == Area::CASTLE && !areaCleared[CASTLE];
    case Encounter::NONE:
        return false;
    }
    return false;
}

// The menu and the interaction dispatcher must agree on the same enemy slots.
int World::firstAvailableMonster() const {
    if (canStartEncounter(Encounter::FOREST))  return MOUSE;
    if (canStartEncounter(Encounter::KNIGHTS)) return FIRST_KNIGHT;
    if (canStartEncounter(Encounter::GENERAL)) return GENERAL;
    if (canStartEncounter(Encounter::CASTLE))  return WIZARD;
    return -1;
}

int World::getInteractionCount() const {
    int first = firstAvailableMonster();
    if (first == FIRST_KNIGHT)
        return KNIGHT_COUNT;
    if (first >= 0)
        return 1;
    if (wildPet && currentArea == Area::FOREST && !isBattleActive() && !won)
        return 1;
    return 0;
}

Interactable& World::interactionAt(int index) {
    if (index < 0 || index >= getInteractionCount())
        throw std::out_of_range("Choose a listed encounter.");
    int first = firstAvailableMonster();
    if (first < 0)
        return *wildPet;
    return *monsters[first + index];
}

void World::interactWith(int index) {
    requirePlayable();
    if (isBattleActive())
        throw std::logic_error("You are already in a battle.");
    Interactable& entity = interactionAt(index);
    entity.interact(*hero);
}

void World::recruitPet(Pet& companion) {
    requirePlayable();
    if (isBattleActive() || currentArea != Area::FOREST || wildPet != &companion)
        throw std::logic_error("Spark is not available here.");
    hero->adoptPet(wildPet);
    wildPet = nullptr;
    if (events)
        *events << "Spark joins you! Use 8 once per battle for +3 damage.\n";
}

void World::startBattle(Monster& monster) {
    requirePlayable();
    int slot = 0;
    while (slot < monsterCount && monsters[slot] != &monster)
        ++slot;
    if (slot == monsterCount || !monster.isAlive())
        throw std::invalid_argument("Choose a living enemy in this world.");

    Encounter encounter = Encounter::KNIGHTS;
    if (slot == MOUSE)
        encounter = Encounter::FOREST;
    else if (slot == GENERAL)
        encounter = Encounter::GENERAL;
    else if (slot == WIZARD)
        encounter = Encounter::CASTLE;
    if (!canStartEncounter(encounter))
        throw std::logic_error("This encounter is unavailable.");
    prepareEncounter(encounter);
}

void World::prepareEncounter(Encounter encounter) {
    resetBattle();
    activeEncounter = encounter;
    targetCount = 1;
    switch (encounter) {
    case Encounter::FOREST:  firstTargetIndex = MOUSE; break;
    case Encounter::KNIGHTS:
        firstTargetIndex = FIRST_KNIGHT;
        targetCount = KNIGHT_COUNT;
        break;
    case Encounter::GENERAL: firstTargetIndex = GENERAL; break;
    case Encounter::CASTLE:  firstTargetIndex = WIZARD; break;
    case Encounter::NONE:    targetCount = 0; break;
    }
    if (events)
        *events << "Battle begins. You move first.\n";
}

const Monster& World::getTarget(int index) const {
    if (index < 0 || index >= targetCount)
        throw std::out_of_range("Choose a listed enemy.");
    return *monsters[firstTargetIndex + index];
}

Monster& World::targetAt(int index) {
    if (!getTarget(index).isAlive())
        throw std::logic_error("That enemy is defeated. Choose a living target.");
    return *monsters[firstTargetIndex + index];
}

void World::performTurn(Action action, int targetIndex) {
    requirePlayable();
    if (!isBattleActive())
        throw std::logic_error("Start a battle with option 4 first.");

    // Check the target and action before spending MP, durability or pet help.
    Monster& target = targetAt(targetIndex);
    int damage;
    switch (action) {
    case Action::NORMAL_ATTACK:
        damage = hero->normalAttackDamage();
        break;
    case Action::CAST_SKILL:
        damage = hero->castSkill(target.getWeakness());
        break;
    default:
        throw std::invalid_argument("Choose a normal attack or a spell.");
    }

    target -= damage;
    if (events)
        *events << "You hit enemy " << targetIndex + 1 << " for " << damage
                << " damage. HP left: " << target.getHitPoints() << ".\n";
    if (!target.isAlive())
        onMonsterDefeated(target);

    performEnemyTurn();
}

void World::onMonsterDefeated(Monster& monster) {
    if (!monster.claimReward())
        return;

    int oldLevel = hero->getLevel();
    *hero += monster.getExperienceReward();
    if (events) {
        *events << "Enemy defeated. +" << monster.getExperienceReward() << " XP.\n";
        if (hero->getLevel() != oldLevel)
            *events << "Level " << hero->getLevel() << "! HP and MP refilled.\n";
    }

    // The new level determines which drops are eligible.
    Item* reward = lootTable.takeRandom(hero->getLevel());
    if (!reward) {
        if (events)
            *events << "No eligible loot remains.\n";
        return;
    }
    bool isSword = reward->getKind() == Item::Kind::SWORD;
    bool kept = hero->receiveReward(reward);
    // A rejected reward has already been deleted.
    if (events) {
        if (kept) {
            *events << (isSword ? "Equipped: " : "Added: ");
            reward->write(*events);
            *events << '\n';
        } else {
            *events << (isSword ? "Kept your current sword.\n"
                                : "Potion bag full. The new potion was discarded.\n");
        }
    }
}

void World::performEnemyTurn() {
    bool anyoneAlive = false;
    for (int i = 0; i < targetCount; ++i) {
        const Character& enemy = getTarget(i);
        if (!enemy.isAlive())
            continue;
        anyoneAlive = true;
        int damage = enemy.getAttackDamage();
        *hero -= damage;
        if (events)
            *events << "Enemy " << i + 1 << " hits you for " << damage << " HP.\n";
        if (!hero->isAlive()) {
            reviveHero();
            return;
        }
    }
    if (!anyoneAlive)
        finishEncounter();
}

bool World::drinkPotion(int index) {
    requirePlayable();
    if (!hero->drinkPotion(index))
        return false;
    if (events)
        *events << "Potion used. HP " << hero->getHitPoints()
                << ", MP " << hero->getMagic() << ".\n";
    if (isBattleActive())
        performEnemyTurn();
    return true;
}

void World::requestPetAssist() {
    requirePlayable();
    if (!isBattleActive())
        throw std::logic_error("Request help during a battle.");
    if (!hero->getPet())
        throw std::logic_error("No companion has joined you.");
    hero->getPet()->assist(*hero);
    if (events)
        *events << "Spark is ready. Your next attack gets +3 damage.\n";
}

void World::finishEncounter() {
    switch (activeEncounter) {
    case Encounter::FOREST:
        areaCleared[FOREST] = true;
        if (!petLotteryDone) {
            petLotteryDone = true;
            if (roll(0, 1) == 1)
                wildPet = new Pet(*this);
        }
        if (events) {
            if (wildPet)
                *events << "Spark the Firefly appears! Recruit her with 4 or return later.\n";
            *events << "The All-Knowing Monk points you toward the Hills of Light (3).\n";
        }
        break;
    case Encounter::KNIGHTS:
        areaCleared[HILLS] = true;
        if (events)
            *events << "The three knights fall. The castle is open.\n"
                    << "Defeat the General (4) to weaken the Wizard by 8 HP,\n"
                    << "or enter the castle (3) and give up the shortcut.\n";
        break;
    case Encounter::GENERAL:
        generalDefeated = true;
        *monsters[WIZARD] -= SHORTCUT_DAMAGE;
        if (events)
            *events << "Shortcut unlocked. The Dark Wizard loses 8 starting HP.\n";
        break;
    case Encounter::CASTLE:
        areaCleared[CASTLE] = true;
        won = true;
        if (events)
            *events << "\nVictory! You recover the spell-breaking potion from the Wizard.\n"
                    << "Back at the palace, the princess opens her eyes. The spell is broken.\n";
        break;
    case Encounter::NONE:
        break;
    }
    resetBattle();
}

void World::reviveHero() {
    // Replace only this encounter. Even its defeated knights are new enemies.
    for (int i = 0; i < targetCount; ++i) {
        Monster*& slot = monsters[firstTargetIndex + i];
        Monster* fresh = createMonster(slot->getType());
        delete slot;
        slot = fresh;
    }
    hero->revive();
    resetBattle();
    if (events)
        *events << "The Resurrection Stone brings you back to the start of the "
                << AREA_NAMES[static_cast<int>(currentArea)]
                << ". HP and MP restored. Your progress is safe.\n";
}

void World::writeStatus(std::ostream& out) const {
    requireGame();
    out << *hero << "\nArea: " << AREA_NAMES[static_cast<int>(currentArea)]
        << "\nForest: " << (areaCleared[FOREST] ? "cleared" : "mouse ahead")
        << " | Knights: " << (areaCleared[HILLS] ? "defeated" : "standing")
        << " | General: " << (generalDefeated ? "defeated" : castleEntered ? "skipped" : "undefeated")
        << "\nCastle: " << (won ? "princess rescued" : castleEntered ? "entered" :
                          areaCleared[HILLS] ? "open" : "locked") << '\n';
    if (wildPet && !won)
        out << "Spark is waiting in the Dark Forest.\n";
    if (isBattleActive())
        writeTargets(out);
}

void World::writeInventory(std::ostream& out) const {
    requireGame();
    hero->writeInventory(out);
}

void World::writeAreas(std::ostream& out) const {
    requireGame();
    for (int i = 0; i < AREA_COUNT; ++i) {
        Area area = static_cast<Area>(i);
        if (isAreaUnlocked(area)) {
            out << "  " << i + 1 << ". " << AREA_NAMES[i];
            if (area == currentArea)
                out << " (here)";
            if (area == Area::CASTLE && !castleEntered && !generalDefeated)
                out << " (entering skips the General)";
            out << '\n';
        }
    }
}

void World::writeInteractions(std::ostream& out) const {
    requirePlayable();
    if (isBattleActive())
        throw std::logic_error("You are already in a battle.");
    int count = getInteractionCount();
    if (count == 0) {
        out << "No encounters left here. Choose another area (3).\n";
        return;
    }
    int first = firstAvailableMonster();
    if (first < 0) {
        out << "  1. Recruit Spark the Firefly (+3 once per battle)\n";
        return;
    }
    if (first == FIRST_KNIGHT)
        out << "Choosing any knight starts a battle against all three.\n";
    for (int i = 0; i < count; ++i)
        out << "  " << i + 1 << ". " << *monsters[first + i] << '\n';
}

void World::writeTargets(std::ostream& out) const {
    requirePlayable();
    if (!isBattleActive())
        throw std::logic_error("Start a battle with option 4 first.");
    for (int i = 0; i < targetCount; ++i) {
        const Monster& target = getTarget(i);
        if (target.isAlive())
            out << "  " << i + 1 << ". " << target << '\n';
    }
}
