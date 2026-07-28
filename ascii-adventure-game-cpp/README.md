# ASCII Adventure Game in C++

A Windows console adventure game built in C++ using a large two-dimensional character array and hand-drawn ASCII graphics. The project implements a scrolling world, combat mechanics, multiple enemies, traps, moving platforms, and boss encounters without using a game engine.

## Gameplay Demo

[▶ Watch the full gameplay demo](demo/gameplay-demo.mp4) — approximately 3 minutes and 40 seconds.

<table>
  <tr>
    <td><img src="docs/screenshots/elephant-encounter.jpg" alt="Elephant encounter" width="420"></td>
    <td><img src="docs/screenshots/spaceship-encounter.jpg" alt="Spaceship encounter" width="420"></td>
  </tr>
  <tr>
    <td align="center"><b>Enemy Encounter</b></td>
    <td align="center"><b>Spaceship Section</b></td>
  </tr>
</table>

<img src="docs/screenshots/boss-encounter.jpg" alt="Boss encounter" width="840">

## Highlights

- `200 x 950` character-based world map
- Camera system that renders a `40 x 155` viewport around the player
- Hand-crafted ASCII hero, enemies, objects, and environment
- Up to 20 simultaneous player bullets
- Directional laser attack
- Enemy health and player power indicators
- Enemy behaviours for an elephant, spider, heron, dragon, and final boss
- Moving boat, elevator, spaceship, doors, ladders, traps, and projectiles
- Collision detection, knockback, damage, coins, and collectible diamonds
- Continuous update loop with keyboard input

## Controls

| Key | Action |
|---|---|
| `A` | Move left |
| `D` | Move right |
| `W` | Move up or climb |
| `S` | Move down or climb |
| `Space` | Jump or detach from a ladder |
| `F` | Fire a bullet |
| `L` | Fire the laser |

Use a sufficiently large Windows console window for the intended viewport.

## Requirements

- Windows 10 or Windows 11
- Visual Studio 2022 with the **Desktop development with C++** workload
- A console that supports the extended characters used by the game

## Build and Run

Open a **Visual Studio Developer Command Prompt**, navigate to the repository, then run:

```bat
build.bat
run.bat
```

Alternatively, build with CMake:

```bat
cmake -S . -B build
cmake --build build --config Release
```

## Technical Notes

The original academic source was preserved as a single-file implementation. The repository changes the non-standard `void main()` entry point to `int main()` so the program follows the standard C++ entry-point signature. The gameplay logic and ASCII artwork remain unchanged.

## Current Limitations

- Windows-specific because it uses `windows.h` and `conio.h`
- Most systems are implemented in one large source file
- Game timing depends on the console update loop rather than a fixed delta-time system
- Some game state and collision values are represented by hard-coded coordinates

## Suggested Improvements

- Split rendering, hero, enemies, weapons, map, and game loop into separate files
- Introduce classes and reusable sprite data structures
- Add a title screen, pause menu, and explicit victory screen
- Use frame-independent timing
- Add automated tests for collision and movement functions

## Author

Ziad Mohamed
