<h1 align="center">Nitrogen</h1>

<p align="center">
  An internal training and research base for <b>Left 4 Dead</b>, with a fully rebuilt menu and eleven interchangeable menu designs.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/game-Left%204%20Dead-8B0000?style=for-the-badge" alt="Game: Left 4 Dead">
  <img src="https://img.shields.io/badge/platform-Windows%20x86-0078D6?style=for-the-badge" alt="Platform: Windows x86">
  <img src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=for-the-badge" alt="Language: C++17">
  <img src="https://img.shields.io/badge/toolset-MSVC%20v143-5C2D91?style=for-the-badge" alt="Toolset: MSVC v143">
</p>

<p align="center">
  <img src="docs/screenshots/nitrogen.png" alt="The Nitrogen menu design" width="640">
</p>

> [!IMPORTANT]
> Nitrogen is made for **educational and research purposes**: learning how a Source engine game works from the inside (interfaces, hooks, entities, rendering and input). Use it only in offline games, local servers or servers you own.

> [!CAUTION]
> Using third-party software on VAC-secured servers can get your Steam account permanently banned. You are solely responsible for how you use this project.

## Table of contents

- [Overview](#overview)
- [Features](#features)
- [Menu designs](#menu-designs)
- [Getting started](#getting-started)
- [Configs](#configs)
- [Project structure](#project-structure)
- [Credits](#credits)
- [Disclaimer](#disclaimer)

## Overview

Nitrogen is an internal module (`pol.dll`) for the original Left 4 Dead. It runs inside the game, reads the game's own interfaces and entities, and draws everything with the game's own VGUI surface, so the menu, ESP and radar look and behave like part of the game.

It is a rebuild of an earlier private Nitrogen build whose source code was lost. Every feature of that build was recreated on top of [Lak3's l4d1-internal-base](https://github.com/Lak3/l4d1-internal-base), together with the features of its premium edition and a completely new menu.

**Highlights**

- A full-featured menu with checkboxes, sliders, dropdowns, colour pickers, key binders and text fields
- Eleven complete menu designs, switchable at any time from the Themes page
- Configs that can be created, loaded, saved and deleted from inside the game
- While the menu is open the cursor is free, mouse look stops and Nitrogen's own hotkeys are paused, so nothing fires by accident
- Draggable radar and extra windows that stay on screen with the menu closed

> [!TIP]
> Press <kbd>Insert</kbd> to open and close the menu. The key can be changed under **Settings > General**.

## Features

<details open>
<summary><b>Combat</b></summary>

| Page | What it does |
| --- | --- |
| **Aimbot** | Hold key, FOV, smoothing and four aim methods: *Plain*, *Smooth*, *Silent* and *Perfect silent*. Targets are sorted by *Closest to crosshair* or *Smallest distance*. Auto shoot, auto pistol and auto wall, with a choice of hitbox (*Head* or *Chest*) and an option to scan for other visible hitboxes. |
| **Targets** | Choose what the aimbot aims at: players (optionally ignoring your team), common infected (optionally ignoring those near a pipe bomb or on fire), special infected and witches (optionally ignoring calm ones). |
| **Accuracy** | No-spread and no-recoil compensation, and an option to disable animation interpolation. |
| **Triggerbot** | Fires when your crosshair is on a target: an optional hold key, a delay in milliseconds, head only, and its own choice of targets. |
| **Auto shove** | Shoves common and special infected automatically when they come within range. |

</details>

<details open>
<summary><b>Visuals</b></summary>

| Page | What it does |
| --- | --- |
| **Players** | Names, active weapons, conditions, health (*Text*, *Bar* or both), 2D or 3D boxes, snap lines (*Bottom*, *Top* or *Center*) and off-screen arrows, filtered by *Everyone*, *Survivors* or *Infected*, with custom name and weapon colours. |
| **Infected** | The same options for common and special infected. |
| **Witches** | Names, conditions, boxes, lines and off-screen arrows. |
| **Items** | Weapon spawns and ammo piles (name, or name with a 2D or 3D box), active throwables, and filters for guns, healing items and throwables. |
| **General** | Master switch, and the radius and maximum distance of the off-screen arrows. |
| **View** | Remove visual recoil, a third-person camera with its own toggle key and distance, and a custom viewmodel FOV. |
| **Chams** | Coloured models for players, common infected, special infected and witches, with five materials (*Original*, *Debug*, *Shaded*, *Shiny*, *Flat*), alpha, drawing through walls, engine lighting suppression and chams on the active weapon. |
| **Glow** | Three glow styles (*Blur*, *Outline*, *Team Fortress 2*), coloured by team or by health, for players, infected, witches, weapon spawns and ammo piles. |
| **Radar** | A square or circular radar with range, size and centre lines. Player icons can be the default icons or **Steam avatars**, with outlines and icon sizes for every kind of target. Drag it anywhere on the screen. |

</details>

<details open>
<summary><b>Misc</b></summary>

| Page | What it does |
| --- | --- |
| **Movement** | Bunnyhop, auto strafe, anti fall damage and a speed hack on a hold key. |
| **Settings** | Menu key, accent colour and a button that resets every setting to its default. |
| **Configs** | Create, load, save and delete named configs, and open the configs folder. |
| **Themes** | Pick the menu design. The Nitrogen design adds colour presets, custom colours, opacity, rounding, a rainbow accent and a background dim. |
| **Credits** | The people behind the project, and a *Display info* switch that shows extra game information on screen. |

</details>

## Menu designs

Every design has exactly the same features; only the look changes. Pick one under **Themes > Design > Menu design**. The switch is instant and is saved with your config.

| Design | Look |
| --- | --- |
| **Nitrogen** | The default design: an orange accent, a sidebar with expandable sections and breadcrumbs over the page. Fully customisable from the Themes page. |
| **Monolith** | Flat greys with thin slate-blue lines and a plain row of tabs. Optional **Keybinds** window. |
| **ev0m** | Near-black with a bright blue, icon tabs along the bottom and the pages listed on the left. Optional **Keybindings** and **Spectating** windows. |
| **Primordial** | Dark greys with dusty pink lines, icon tabs along the bottom and the title in the header. |
| **Pandora** | Blue-black with a soft purple, and an icon rail that smoothly slides open to show the section names. |
| **Gila Monster** | Green-tinted blacks with a muted purple and a sidebar grouped under Aimbot, Visuals and Misc. |
| **Neverlose** | Near-black with a bright blue and toggle switches, showing your Steam avatar and name. |
| **Holia** | Soft greys with a dusty mauve and a profile card with your Steam avatar and name. |
| **Cobalt** | Blue-greys with a bright blue, a navigation sidebar with icons and your Steam avatar and name at the bottom. |
| **Synthetic** | Lilac on blue-black, with the sections in hexagons beside the window and the title written down its side. |
| **Sakura** | Black with a hot pink, small top tabs, the pages in a box on the left and a footer line. |

> [!NOTE]
> Extra windows (keybinds and spectators) are switched on from the design's own section of the Themes page. They stay on screen while the menu is closed, and they can be dragged anywhere.

### Gallery

<table>
  <tr>
    <td align="center"><img src="docs/screenshots/nitrogen_themes.png" alt="Nitrogen, Themes page"><br><sub><b>Nitrogen</b>, Themes page</sub></td>
    <td align="center"><img src="docs/screenshots/monolith.png" alt="Monolith"><br><sub><b>Monolith</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/ev0m.png" alt="ev0m"><br><sub><b>ev0m</b></sub></td>
    <td align="center"><img src="docs/screenshots/primordial.png" alt="Primordial"><br><sub><b>Primordial</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/pandora.png" alt="Pandora"><br><sub><b>Pandora</b></sub></td>
    <td align="center"><img src="docs/screenshots/gila_monster.png" alt="Gila Monster"><br><sub><b>Gila Monster</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/neverlose.png" alt="Neverlose"><br><sub><b>Neverlose</b></sub></td>
    <td align="center"><img src="docs/screenshots/holia.png" alt="Holia"><br><sub><b>Holia</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/cobalt.png" alt="Cobalt"><br><sub><b>Cobalt</b></sub></td>
    <td align="center"><img src="docs/screenshots/synthetic.png" alt="Synthetic"><br><sub><b>Synthetic</b></sub></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/screenshots/sakura.png" alt="Sakura"><br><sub><b>Sakura</b></sub></td>
    <td></td>
  </tr>
</table>

> [!NOTE]
> The screenshots show the menu on a plain background. In the game it is drawn over the game itself, with the same fonts and colours.

## Getting started

### Requirements

- Windows
- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload (MSVC v143 toolset)
- Left 4 Dead (the original 2008 game) on Steam

### Building

1. Clone the `menu-ui` branch, which holds Nitrogen:

   ```powershell
   git clone -b menu-ui https://github.com/iRelapsedx/l4d1-internal-base.git
   ```

2. Open `Nitrogen_L4D.sln` in Visual Studio 2022.
3. Select the **Release** configuration and the **x86** platform.
4. Build the solution (<kbd>Ctrl</kbd> + <kbd>Shift</kbd> + <kbd>B</kbd>). The module is written to `Release\pol.dll`.

> [!WARNING]
> Nitrogen is a 32-bit module and only works with an **x86** build. An x64 build will not load into the game.

### Usage

1. Start Left 4 Dead and wait for the main menu.
2. Load `pol.dll` into `left4dead.exe` with the DLL loader of your choice.
3. Press <kbd>Insert</kbd> to open the menu. The watermark in the top-left corner confirms that Nitrogen is running.

## Configs

Configs are stored next to the game, in:

```
left 4 dead\Nitrogen\Configs
```

Use **Settings > Configs** to create a config, then load, save or delete it at any time. **Open folder** opens this folder in Explorer. A config holds every setting, including the selected menu design and its colours.

## Project structure

```
l4d1-internal-base
├── DllMain.cpp        Entry point of the module
├── Entry/             Start-up and shut-down: interfaces, hooks and drawing
├── Features/          Aimbot, AutoShove, Chams, Config, ESP, Glow, Indicators, Info,
│                      Menu, Movement, NoSpread, Radar, Thirdperson, Triggerbot, Vars
├── Hooks/             Hooks on game functions (client mode, rendering, input, VGUI, WndProc)
├── SDK/               Game SDK, drawing manager, Steam avatars and game utilities
├── Util/              Hooking, interfaces, maths, netvars, offsets and pattern scanning
└── docs/screenshots/  Images used in this README
```

## Credits

| Contributor | Contribution |
| --- | --- |
| [**iRelapsedx**](https://github.com/iRelapsedx) | Menu base and designs, new features, aimbot and accuracy, ESP and radar, chams and glow, movement and view |
| [**Lak3**](https://github.com/Lak3) | The original [l4d1-internal-base](https://github.com/Lak3/l4d1-internal-base): SDK and interfaces, hooks, offsets and netvars, drawing, maths and utilities, the first ESP, no-spread and speed |
| **Weave** | Menu design and inspiration |
| **OfficialModdz** | Testing and finding bugs |

The looks of the extra menu designs are based on the menu previews collected in [Ch1nChun/ImGuiMenu-s](https://github.com/Ch1nChun/ImGuiMenu-s). Only their looks were recreated; every design runs on Nitrogen's own menu code.

## Disclaimer

This project is provided as-is, for educational purposes only, without any warranty. The authors are not responsible for any consequences of its use, including account bans.

Left 4 Dead, Steam and VAC are trademarks of Valve Corporation. This project is not affiliated with or endorsed by Valve.
