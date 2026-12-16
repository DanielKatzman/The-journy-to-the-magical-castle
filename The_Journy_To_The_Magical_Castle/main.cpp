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
    world.writeStatus(std::cout);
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
        world.chooseArea(static_cast<World::Area>(area - 1));
        break;
    }
    case 4: {
        world.writeInteractions(std::cout);
        int count = world.getInteractionCount();
        if (count > 0) {
            int entity = readNumber("Encounter (0 to go back): ", 0, count);
            if (entity != 0)
                world.interactWith(entity - 1);
        }
        break;
    }
    case 5: {
        world.writeTargets(std::cout);
        int target = readNumber("Enemy: ", 1, world.getTargetCount());
        int attack = readNumber("Attack: 1 Normal, 2 Spell: ", 1, 2);
        world.performTurn(static_cast<World::Action>(attack), target - 1);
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
        if (potion != 0 && !world.drinkPotion(potion - 1))
            std::cout << "That meter is full. Potion and turn saved.\n";
        break;
    }
    case 8:
        world.requestPetAssist();
        break;
    }
}
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    World world(std::cout);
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
