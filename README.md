# The Journey to the Magical Castle

A C++20 course project: a text-based role-playing adventure through a forest,
the hills and a magical castle.

The repository currently contains the declarations for the 11-class design.
The class method definitions and interactive game loop are still to be written.
`main.cpp` is currently a placeholder.

## Open the project

Install Visual Studio with the **Desktop development with C++** workload, then
open `The_Journy_To_The_Magical_Castle.slnx` from the repository root.
The project uses C++20 and the Visual Studio v145 toolset.

## Repository layout

```text
The-journy-to-the-magical-castle/
|-- .gitattributes
|-- .gitignore
|-- README.md
|-- The_Journy_To_The_Magical_Castle.slnx
`-- The_Journy_To_The_Magical_Castle/
    |-- The_Journy_To_The_Magical_Castle.vcxproj
    |-- The_Journy_To_The_Magical_Castle.vcxproj.filters
    |-- main.cpp
    |-- Character.h
    |-- Human.h
    |-- Interactable.h
    |-- Item.h
    |-- LootTable.h
    |-- Monster.h
    |-- Pet.h
    |-- Potion.h
    |-- Skill.h
    |-- Sword.h
    `-- World.h
```

Keeping the headers and implementations together in the project directory is
suitable for this course project. When implementing a class, add its matching
source file beside its header, for example `Human.h` and `Human.cpp`.

The **Header Files** and **Source Files** nodes in Visual Studio are logical
groups managed by the filters file. They do not need to be physical directories.
See [Microsoft's explanation of project filters](https://learn.microsoft.com/en-us/cpp/build/reference/vcxproj-filters-files).

## How headers and source files work

- A `.h` file declares a class: its fields, constructors and method signatures.
  It uses an include guard to avoid repeated declarations.
- The matching `.cpp` file includes that header and defines its methods, such as
  `int Human::getAttackDamage() const`. Non-inline method definitions belong in
  one source file rather than being repeated across headers.
- `main.cpp` will contain the input/menu loop and call the `World` manager.
- When adding a new `.cpp` file, use **Add > New Item** or **Add > Existing Item**
  on the Visual Studio project so that it is registered for compilation.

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
