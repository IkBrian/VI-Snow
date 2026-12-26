<div align="center">

<img src="docs/banner.png" width="100%" alt="VI-Snow: let it snow in Leonida">

# VI-Snow

**Let it snow in *Grand Theft Auto VI* (game build `1.0.2.1`)**<br>
*The game has its own snow but never turns it on. Press F11 and Leonida turns white. One DLL, nothing else to install.*

<a href="https://github.com/IkBrian/VI-Snow/releases/latest"><img src="https://img.shields.io/badge/Download-VI--Snow.dll-c9349b?style=for-the-badge" alt="Download VI-Snow.dll"></a>

[![Release](https://img.shields.io/github/v/release/IkBrian/VI-Snow?style=flat-square&color=c9349b&label=release&labelColor=1d0a33)](https://github.com/IkBrian/VI-Snow/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/IkBrian/VI-Snow/total?style=flat-square&color=8e2a8c&labelColor=1d0a33)](https://github.com/IkBrian/VI-Snow/releases)
![One DLL](https://img.shields.io/badge/install-one_DLL-ff9b55?style=flat-square&labelColor=1d0a33)
![Runner compatible](https://img.shields.io/badge/runner-compatible-b56bff?style=flat-square&labelColor=1d0a33)
[![License](https://img.shields.io/github/license/IkBrian/VI-Snow?style=flat-square&color=f36a78&labelColor=1d0a33)](LICENSE)

**[Preview](#preview)** · **[Features](#features)** · **[Install](#install)** · **[How it works](#how-it-works)** ·
**[Known issues](#known-issues)** · **[Building](#building)** · **[More mods](#more-gta-vi-mods)**

</div>

---

## Preview

<div align="center">

<table>
<tr>
<td align="center"><img src="docs/snow-parking.png" width="420" alt="A red sports car in a snow-covered car park by a river, a motorhome and a bridge behind it"><br><sub>A car park by the river, under snow</sub></td>
<td align="center"><img src="docs/snow-park.png" width="420" alt="A snowy path through a park in Vice City, palm trees and white plants, towers behind"><br><sub>Snow under the palm trees in Vice City</sub></td>
</tr>
</table>

</div>

## Features

| | |
| --- | --- |
| ❄️ **Snow on the ground** | Roads, grass, roofs, trees and parked cars turn white, Vice City included. |
| 🌨️ **Falling snow** | Rain and other weather fall as snow. |
| ⌨️ **One key** | **F11** turns it on and off, any time. |
| ↩️ **Nothing kept** | Turn it off and the game's own values go back. Nothing goes into your save or the game files. |

## Install

> [!IMPORTANT]
> VI-Snow works with **one game build only**: the Xbox Series ("Scarlett") version **1.0.2.1**. It checks the build
> and stays off on any other version. Use it with your own copy of the game.
> It works with any runner that runs this build and can load a DLL into the game.

1. **Download** `VI-Snow.dll` from the [latest release](https://github.com/IkBrian/VI-Snow/releases/latest).
2. **Drop it** in your runner's `mods` folder, for example `VODKA\mods\VI-Snow.dll`.
3. **Start the game** and load into the world.
4. Press **F11** to turn the snow on or off.

What the mod did is written to `VI-Snow.log` next to the DLL.

## How it works

The engine still has a full snow system: a renderer that lays snow over everything drawn, and a weather setting that
turns rain into snow. No weather in the game ever switches them on. The mod flips those switches, points the ground
snow at the game's plain white texture (the game ships no snow texture of its own), and puts every value back when
you turn it off.

## Known issues

- **Falling flakes can look dark in shade and at night.** The game lights them only by the sun.
- **Fields far away can stay green** until you come closer.
- **Snow only settles on surfaces that are close to flat.**
- If something looks wrong, open an issue and attach `VI-Snow.log`.

## Building

Needs Visual Studio (or Build Tools) with "Desktop development with C++".

```
git clone https://github.com/IkBrian/VI-Snow
cd VI-Snow
build.bat
```

`build.bat` makes `VI-Snow.dll` and runs its self-check against fake game memory (`rundll32 VI-Snow.dll,Test`, no
game needed). Set `MODS_DIR` to your mods folder first to have it copy the DLL there.

## More GTA VI mods

<div align="center">

<sub>All free and open source, and they work together on game build 1.0.2.1.</sub>

<table>
<tr>
<td align="center" width="50%" valign="top">
<a href="https://github.com/IkBrian/VI-Trainer"><img src="https://raw.githubusercontent.com/IkBrian/VI-Trainer/main/docs/store/banner.png" alt="VI Trainer"></a><br>
<b><a href="https://github.com/IkBrian/VI-Trainer">VI Trainer</a></b><br>
<sub>God mode, noclip, 329 vehicles, 106 weapons, a gravity gun and teleports</sub><br><br>
<a href="https://github.com/IkBrian/VI-Trainer/releases/latest"><img src="https://img.shields.io/badge/Download-c9349b?style=flat-square" alt="Download VI Trainer"></a>
</td>
<td align="center" width="50%" valign="top">
<a href="https://github.com/IkBrian/VI-Presence"><img src="https://raw.githubusercontent.com/IkBrian/VI-Presence/main/docs/modpage/banner.png" alt="VI-Presence"></a><br>
<b><a href="https://github.com/IkBrian/VI-Presence">VI-Presence</a></b><br>
<sub>Discord Rich Presence: where you are, your mission, vehicle, weather, money and character</sub><br><br>
<a href="https://github.com/IkBrian/VI-Presence/releases/latest"><img src="https://img.shields.io/badge/Download-c9349b?style=flat-square" alt="Download VI-Presence"></a>
</td>
</tr>
<tr>
<td align="center" width="50%" valign="top">
<a href="https://github.com/IkBrian/VI-CopBlips"><img src="https://raw.githubusercontent.com/IkBrian/VI-CopBlips/main/docs/modpage/banner.png" alt="VI-CopBlips"></a><br>
<b><a href="https://github.com/IkBrian/VI-CopBlips">VI-CopBlips</a></b><br>
<sub>Red and blue flashing cop dots back on the minimap</sub><br><br>
<a href="https://github.com/IkBrian/VI-CopBlips/releases/latest"><img src="https://img.shields.io/badge/Download-c9349b?style=flat-square" alt="Download VI-CopBlips"></a>
</td>
<td align="center" width="50%" valign="top">
<a href="https://github.com/IkBrian/VI-SeaLevel"><img src="https://raw.githubusercontent.com/IkBrian/VI-SeaLevel/main/docs/banner.png" alt="VI-SeaLevel"></a><br>
<b><a href="https://github.com/IkBrian/VI-SeaLevel">VI-SeaLevel</a></b><br>
<sub>Flood the streets, or drain the sea to walk the seabed</sub><br><br>
<a href="https://github.com/IkBrian/VI-SeaLevel/releases/latest"><img src="https://img.shields.io/badge/Download-c9349b?style=flat-square" alt="Download VI-SeaLevel"></a>
</td>
</tr>
<tr>
<td align="center" colspan="2" valign="top">
<a href="https://github.com/IkBrian/VI-Snow"><img src="docs/banner.png" width="50%" alt="VI-Snow"></a><br>
<b>VI-Snow</b><br>
<sub>Let it snow in Leonida: snow on the ground and falling snow, on and off with F11</sub><br><br>
<img src="https://img.shields.io/badge/you're_here-555?style=flat-square" alt="You're here">
</td>
</tr>
</table>

</div>

---

<div align="center">

<sub>Released under the <a href="LICENSE">MIT License</a>.</sub><br>
<sub>VI-Snow is a fan project and isn't affiliated with Rockstar Games or Take-Two Interactive.</sub>

<sub>PortWatch verification: portwatch-verify-m6642jpaqcep</sub>

</div>
