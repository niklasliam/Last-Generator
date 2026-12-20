# Last Generator

**My first C++ project · Solo development · Windows console**

Repair every generator, pull the exit lever three times and escape before the hunter catches you. Every interaction costs a turn. A generator may be within reach, but taking the time to repair it can give the hunter a chance to close the gap.

## How to play

Press **1** to start and choose a map. Start with **Landing Site** to learn the controls, then try **Hollow Fields**, **Forgotten Path** and **The Burrow**.

| Input | Action |
| --- | --- |
| W A S D | Move around the grid |
| Space | Interact with an adjacent object or spend a turn waiting |
| 2 in the main menu | Read the rules and symbol legend |
| 3 in the main menu | Preview the maps |

**Tip** — Drop a pallet to create a vault. You can cross it, but the hunter has to find another route.

## How the pursuit works

I used [breadth-first search](Killer.cpp) to find a shortest path across the grid. A queue holds the tiles to explore, and a record of previous positions lets the hunter trace a route back from the target. Because every step has the same cost, exploring neighboring tiles in order of distance works well for this game.

The [game loop](Game.cpp) handles movement, interactions and pursuit. [Level selection](LevelSelection.cpp) defines each map's starting positions and objectives. [The menu](Engine.cpp) handles navigation between play, instructions and map previews.

## Build on Windows

Open [Last-Generator.sln](Last-Generator.sln) in Visual Studio 2022 with the Desktop development with C++ workload installed. Select **Release | x64** and press **Ctrl+F5**. The build produces **x64/Release/Last-Generator.exe**.

Use a terminal with Unicode support for the map symbols. Original character ASCII art is credited in the game.
