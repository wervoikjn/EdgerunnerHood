# EdgerunnerHood

Source code of `EdgerunnerHood.asi`, the plugin in the mod "Armor of Altair for Naoe" for Assassin's Creed Shadows (single player, version 1.1.13).
A key (T, numpad 9 or R3 twice quickly) puts Naoe's hood up or down, and she does it with her hands.

An `.asi` file is a normal Windows DLL. The Ultimate ASI Loader by ThirteenAG (`winmm.dll` in the mod, not part of this source) loads it when the game starts.

## Build

Install clang, lld and llvm, then run this in the folder:

    bash build.sh

The result is `out/EdgerunnerHood.asi`. It is identical to the file in the mod except for 3 bytes: the build date in the file header.
SHA-256 of the file in the mod: `5959aa42fd92b7618e7fed83e962465eae23eda21e3ec55384ef741a9a87c362`

## What it does on the PC

- It works only inside the game's own process and never opens another one.
- It has no network code.
- In the game folder it reads `EdgerunnerHood.ini` and writes `EdgerunnerHood.log` and `EdgerunnerHood.state` (hood up or down). It writes nothing else. (The `SPY` parts are for testing and are not in the released file.)
- If the game has another version, it writes that into the log and does nothing.

## Why a virus scanner may not like it

- It changes code and values in the game's memory (`VirtualProtect`, `WriteProcessMemory` on its own process), which is how it moves the hood and the arms.
- It checks the hood key with `GetAsyncKeyState`. A keyboard hook on the game's own window thread hides that one key from the game, so it does not also open the map. Keys are never stored or sent.
- It is small, not signed and does not use the usual Windows runtime.

## Files

`hood4.c` main part, `arms_f.h` arm movement, `grip.h` where the hands are, `face.h` and `facetab.h` livelier faces (switched off in the mod), `k.def` and `u.def` the Windows functions it uses.

Made with the help of AI (Claude).
