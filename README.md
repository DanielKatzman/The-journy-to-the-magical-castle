# The Journey to the Magical Castle

A single-player text RPG in C++20. The king gives you the Resurrection Stone.
Choose Wind, Water or Light, find the Monk and break the spell on the princess.

## Run in Visual Studio

Open `The_Journy_To_The_Magical_Castle.slnx` with the **Desktop development with C++**
workload and v145 toolset installed. Select **Debug / x64** and press **Ctrl+F5**.
The project and filters include all twelve game source files.

## Run on macOS or Linux

From the repository root, with a C++20 compiler and CMake 3.16 or later, run

```sh
cmake -S . -B build
cmake --build build
./build/castle
```

On a Mac with the Command Line Tools installed you can also build directly.

```sh
clang++ -std=c++20 -Wall -Wextra -Wpedantic The_Journy_To_The_Magical_Castle/*.cpp -o castle
./castle
```

## Play the first battle

1. Choose **1**, enter a name, and choose an element. Water is useful against the knights.
2. Choose **4**, then **1** to meet the Forest Mouse.
3. Choose **5**, then **1** for the mouse. Choose **1** for a normal attack or **2** for a spell. Repeat if the mouse survives.
4. If Spark appears, choose **4** then **1** to recruit her. You can also return later.
5. Choose **3** then **2** to reach the hills. Meeting any knight starts one battle against all three.
6. After the knights, choose **4** for the optional General or use **3** to travel. Entering the castle closes the General encounter for that game.

| Choice | Action |
| --- | --- |
| 1 | Start a game. Confirm before replacing an active game. |
| 2 | View HP, MP, XP, level, area, progress and any live targets. |
| 3 | Travel to an unlocked area outside battle. |
| 4 | Start an encounter or recruit Spark. |
| 5 | Pick an enemy and attack it. A normal hit costs one sword use. A spell costs 3 MP. |
| 6 | Inspect the equipped sword and numbered potions. |
| 7 | Drink a potion. In battle only a successful drink costs a turn. |
| 8 | Ask Spark for +3 damage on the next successful attack, once per battle. |
| 0 | Exit from the main menu. |

The console uses one-based choices. The C++ methods take zero-based indices.
Knight numbers stay fixed throughout the battle. An enemy's HP and attack
are rolled when it is created. Its attack stays fixed until it is replaced.
The shortcut reduces the Wizard's opening HP by 8 while keeping the original
maximum visible. A defeat restores the same hero and rerolls only the unfinished
encounter. The final quest potion is awarded independently of ordinary loot.

## Review the code

All game files are in `The_Journy_To_The_Magical_Castle/`. Each class has
a header and a matching implementation. No external libraries are required.

- `main.cpp` reads complete lines, checks input, dispatches the eight actions and prints narrative/action messages.
- `World.cpp` validates encounters, resolves turns and rewards, unlocks areas and handles revival. State-changing methods do no output. `performTurn` returns a small `RewardOutcome` enum for the menu to display. Explicit `write...` methods only format object state to a supplied stream.
- `Human.cpp` handles the hero's skill, integer XP, level, equipped sword, companion and potion array. `receiveReward` rejects and deletes rewards above the hero's level. Pet adoption is a private `adoptPet(Pet&)` handoff available only to the owning World; the optional owned member remains `Pet*`.
- `LootTable.cpp` transfers ownership on a draw and uses virtual `clone()` for deep copies.
- `GameUtils.h` contains the shared random roll and element display functions.

## Run the tests

After building with CMake, run the tests from the repository root.

```sh
(cd build && ctest --output-on-failure)
```

The separate `tests/game_tests.cpp` executable checks reward-level eligibility,
ownership, integer level-ups, invalid actions, reward outcomes and 600 seeded journeys across both routes and all three
elements. The exact encounters depend on the platform's random number generator.

## Files committed to Git

| Files | Why they are shared |
| --- | --- |
| `.h` and `.cpp` | The source code. |
| `.slnx` | The solution that opens the project in Visual Studio. |
| `.vcxproj` | The source-file list, compiler standard and build configuration. |
| `.vcxproj.filters` | Consistent Header Files / Source Files grouping. |
| `.gitignore`, `.gitattributes`, `README.md` | Repository rules and documentation. |

The `.vcxproj` and `.vcxproj.filters` files are shared project definitions.
Commit their changes when adding or removing source files. They are separate
from personal settings such as `.vcxproj.user`.

## Files kept only on the local computer

`.gitignore` excludes personal Visual Studio settings and generated output:

- `.vs/`, `*.user`, `*.suo` and IDE databases.
- `Debug/`, `Release/`, `x64/`, `x86/`, `build/`, `bin/` and `obj/` directories.
- Generated binaries, object files, libraries, debug symbols and build logs.

Visual Studio recreates these as needed. They are not necessary for another
student to clone and work on the project.

Before each commit, review **Git Changes** or run `git status --short` and
`git diff`. Commit source changes together with any corresponding project-file
changes, then push the commit to GitHub.
