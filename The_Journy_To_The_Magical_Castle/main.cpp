#include "World.h"
#include <cerrno>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <new>
#include <stdexcept>

namespace {
constexpr int LINE_SIZE = 128;

void readLine(const char* prompt, char* line) {
    std::cout << prompt;
    if (std::cin.getline(line, LINE_SIZE))
        return;
    if (std::cin.eof() || std::cin.bad())
        throw std::ios_base::failure("Input closed.");

    // Discard the rest of an overlong line so it cannot become a menu choice.
    std::cin.clear();
    while (std::cin.get() != '\n' && std::cin) {}
    throw std::invalid_argument("Input too long. Try again.");
}

int readNumber(const char* prompt, int low, int high) {
    char line[LINE_SIZE];
    readLine(prompt, line);
    char* end = nullptr;
    errno = 0;
    long value = std::strtol(line, &end, 10);
    if (end == line || errno == ERANGE)
        throw std::invalid_argument("Enter a whole number.");
    while (std::isspace(static_cast<unsigned char>(*end)))
        ++end;
    if (*end != '\0' || value < low || value > high)
        throw std::invalid_argument("Choose one of the listed numbers.");
    return static_cast<int>(value);
}

void startGame(World& world) {
    if (world.hasGame() && !world.hasWon() &&
        readNumber("Replace this game? 1 Yes, 0 Cancel: ", 0, 1) == 0)
        return;

    char name[LINE_SIZE];
    readLine("Knight's name: ", name);
    int element = readNumber("Element: 1 Wind, 2 Water, 3 Light: ", 1, 3);
    world.newGame(name, static_cast<Skill::Element>(element - 1));
    std::cout << "\nThe Dark Wizard has put the princess into a magical sleep.\n"
              << "The king gives you the Resurrection Stone. Find the All-Knowing Monk\n"
              << "and bring back the potion that can break the spell.\n"
              << "You enter the Dark Forest. A Forest Mouse blocks the path.\n";
    world.writeStatus(std::cout);
}

void showReward(World::RewardOutcome reward) {
    using Outcome = World::RewardOutcome;
    switch (reward) {
    case Outcome::NONE: break;
    case Outcome::NO_ELIGIBLE_ITEM:
        std::cout << "No eligible loot remains.\n"; break;
    case Outcome::SWORD_EQUIPPED:
        std::cout << "A new sword was equipped. View equipment with 6.\n"; break;
    case Outcome::POTION_ADDED:
        std::cout << "A potion was added to your bag.\n"; break;
    case Outcome::SWORD_DISCARDED:
        std::cout << "Kept your current sword. The new sword was discarded.\n"; break;
    case Outcome::POTION_BAG_FULL:
        std::cout << "Potion bag full. The new potion was discarded.\n"; break;
    }
}

void showBattleEnd(const World& world, World::Encounter encounter) {
    if (world.isBattleActive() || encounter == World::Encounter::NONE)
        return;
    using Encounter = World::Encounter;
    bool completed = false;
    switch (encounter) {
    case Encounter::FOREST: completed = world.isAreaUnlocked(World::Area::HILLS); break;
    case Encounter::KNIGHTS: completed = world.isAreaUnlocked(World::Area::CASTLE); break;
    case Encounter::GENERAL: completed = world.isGeneralDefeated(); break;
    case Encounter::CASTLE: completed = world.hasWon(); break;
    case Encounter::NONE: break;
    }
    if (!completed) {
        std::cout << "The Resurrection Stone brings you back to the start of this area.\n"
                  << "HP and MP restored. Your progress is safe.\n";
        return;
    }
    switch (encounter) {
    case Encounter::FOREST:
        if (world.getInteractionCount() > 0)
            std::cout << "Spark the Firefly appears! Recruit her with 4 or return later.\n";
        std::cout << "The All-Knowing Monk points you toward the Hills of Light (3).\n";
        break;
    case Encounter::KNIGHTS:
        std::cout << "The three knights fall. The castle is open.\n"
                  << "Defeat the General (4) to weaken the Wizard by 8 HP,\n"
                  << "or enter the castle (3) and give up the shortcut.\n";
        break;
    case Encounter::GENERAL:
        std::cout << "Shortcut unlocked. The Dark Wizard loses 8 starting HP.\n";
        break;
    case Encounter::CASTLE:
        std::cout << "\nVictory! You recover the spell-breaking potion from the Wizard.\n"
                  << "Back at the palace, the princess opens her eyes. The spell is broken.\n";
        break;
    case Encounter::NONE: break;
    }
}

void showMenu(const World& world) {
    std::cout << '\n';
    if (!world.hasGame()) {
        std::cout << "1 New game    0 Exit\n";
    } else if (world.hasWon()) {
        std::cout << "1 New game    2 Status    6 Equipment    0 Exit\n";
    } else {
        const Human& hero = *world.getHero();
        std::cout << hero.getName() << "   HP " << hero.getHitPoints() << '/'
                  << hero.getMaxHitPoints() << "   MP " << hero.getMagic() << '/'
                  << hero.getMaxMagic() << "   ";
        if (world.isBattleActive())
            std::cout << "In battle (5 to attack)";
        else if (world.getInteractionCount() > 0)
            std::cout << "Encounter available (4)";
        else
            std::cout << "Choose another area (3)";
        std::cout << "\n1 New game    2 Status       3 Travel     4 Encounter\n"
                  << "5 Attack      6 Equipment    7 Potion     8 Pet help    0 Exit\n";
    }
}

void handleChoice(World& world, int choice) {
    if (choice != 1 && !world.hasGame())
        throw std::logic_error("Start a new game first (1).");
    if (world.hasWon() && choice != 1 && choice != 2 && choice != 6)
        throw std::logic_error("The story is over. Choose 1, 2, 6 or 0.");

    // The player sees numbers starting at one. World uses zero-based indices.
    switch (choice) {
    case 1:
        startGame(world);
        break;
    case 2:
        world.writeStatus(std::cout);
        break;
    case 3: {
        if (world.isBattleActive())
            throw std::logic_error("Finish the battle before travelling.");
        world.writeAreas(std::cout);
        int area = readNumber("Area: ", 1, World::AREA_COUNT);
        bool firstCastleVisit = area == 3 && !world.hasEnteredCastle();
        world.chooseArea(static_cast<World::Area>(area - 1));
        if (firstCastleVisit) {
            std::cout << (world.isGeneralDefeated() ? "You take the shortcut.\n" : "You take the long road.\n")
                      << "\"Where is the Monk?\" you call. A figure steps out of the smoke.\n"
                      << "\"The Monk was a disguise! I am the Dark Wizard. I cursed the princess,\n"
                      << "and you followed me straight into my castle!\"\n";
        }
        world.writeStatus(std::cout);
        break;
    }
    case 4: {
        world.writeInteractions(std::cout);
        int count = world.getInteractionCount();
        if (count > 0) {
            int entity = readNumber("Encounter (0 to go back): ", 0, count);
            if (entity != 0) {
                world.interactWith(entity - 1);
                std::cout << (world.isBattleActive() ? "Battle begins. You move first.\n"
                             : "Spark joins you! Use 8 once per battle for +3 damage.\n");
            }
        }
        break;
    }
    case 5: {
        world.writeTargets(std::cout);
        int target = readNumber("Enemy: ", 1, world.getTargetCount());
        int attack = readNumber("Attack: 1 Normal, 2 Spell: ", 1, 2);
        World::Encounter encounter = world.getActiveEncounter();
        int oldLevel = world.getHero()->getLevel();
        int experience = world.getTarget(target - 1).getExperienceReward();
        World::RewardOutcome reward = world.performTurn(static_cast<World::Action>(attack), target - 1);
        if (reward != World::RewardOutcome::NONE)
            std::cout << "Enemy defeated. +" << experience << " XP.\n";
        if (world.getHero()->getLevel() > oldLevel)
            std::cout << "Level " << world.getHero()->getLevel() << "! HP and MP refilled.\n";
        showReward(reward);
        showBattleEnd(world, encounter);
        world.writeStatus(std::cout);
        break;
    }
    case 6:
        world.writeInventory(std::cout);
        break;
    case 7: {
        world.writeInventory(std::cout);
        int count = world.getHero()->getPotionCount();
        if (count == 0) {
            std::cout << "The bag is empty.\n";
            break;
        }
        int potion = readNumber("Potion (0 to go back): ", 0, count);
        if (potion != 0) {
            World::Encounter encounter = world.getActiveEncounter();
            if (!world.drinkPotion(potion - 1))
                std::cout << "That meter is full. Potion and turn saved.\n";
            else {
                std::cout << "Potion used.\n";
                showBattleEnd(world, encounter);
                world.writeStatus(std::cout);
            }
        }
        break;
    }
    case 8:
        world.requestPetAssist();
        std::cout << "Spark is ready. Your next attack gets +3 damage.\n";
        break;
    }
}
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    World world;
    std::cout << "The Journey to the Magical Castle\n";

    while (true) {
        try {
            showMenu(world);
            int choice = readNumber("Choice: ", 0, 8);
            if (choice == 0)
                break;
            handleChoice(world, choice);
        } catch (const std::ios_base::failure&) {
            break;
        } catch (const std::bad_alloc&) {
            std::cerr << "Not enough memory to continue.\n";
            return 1;
        } catch (const std::exception& error) {
            std::cout << error.what() << '\n';
        }
    }
    std::cout << "Goodbye!\n";
    return 0;
}
