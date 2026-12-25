# VI-Snow

Turns on GTA VI's own snow. The game has a snow system but never uses it. Press **F11** in game to switch it on or off.

With it on:

- snow lies on the ground, roofs, trees and parked cars, Vice City included
- rain and other weather fall as snow

Turning it off puts the game's own values back. It does not touch your saves or the game files.

## Install

Copy `VI-Snow.dll` into your runner's `mods` folder (for example `VODKA\mods`). It works with any runner that runs game build **1.0.2.1** and can load a DLL into the game. It does nothing on other builds.

What it did is written to `VI-Snow.log` next to the DLL.

Don't use it together with another snow or weather mod that turns on the game's snow, since both change the same settings.

## Known limits

- Falling flakes can look dark in shade and at night, because the game lights them only by the sun.
- Fields far away can stay green until you come closer.
- Snow settles only on surfaces that are close to flat.

## Build

Needs the Visual Studio C++ build tools. Run `build.bat`. It builds `VI-Snow.dll` and runs a self-check against fake game memory (`rundll32 VI-Snow.dll,Test`). Set `MODS_DIR` first to have it copy the DLL into your mods folder.

## Credits

Snow addresses from [dynamic-weather-seasons](https://github.com/kGierek/dynamic-weather-seasons) by kGierek. The code here is separate.

## License

MIT
