# Minesweeper

A classic Minesweeper game built with C++ and SDL3. Clear the safe tiles, use the numbered clues to locate the mines, and flag the spots you suspect are dangerous.

## Features

- 16 × 16 board with 40 randomly placed mines
- Numbered clues show how many mines surround a revealed tile
- Empty areas open automatically when revealed
- Left-click to reveal a tile and right-click to toggle a flag
- Win by revealing every safe tile; hitting a mine ends the game

## Requirements

- Windows
- Visual Studio 2022 with the **Desktop development with C++** workload
- SDL3 and SDL3_ttf development libraries
- Arial at `C:/Windows/Fonts/arial.ttf` (used by the game for text)

## Build and run

1. Open `Project1.sln` in Visual Studio.
2. Make sure the SDL3 and SDL3_ttf include, library, and runtime DLL paths match your installation.
3. Select **x64** and **Debug** or **Release**.
4. Build and run the `Project1` target.

The Visual Studio project currently contains a local SDL installation path. Update the include and library directories in `Project1.vcxproj` before building on another computer. The game also expects the Arial font at the Windows path listed above.

## Controls

| Action | Control |
| --- | --- |
| Reveal a tile | Left mouse button |
| Place or remove a flag | Right mouse button |
