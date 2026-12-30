# UltraCombo for AmigaOS 4

The AmigaOS 4 port of [UltraCombo](https://github.com/thefixinhixon/UltraCombo)
by thefixinhixon: native ports of the Killer Instinct arcade games.

| | Plays | MAME set | Versions |
|---|---|---|---|
| **UltraCombo** | Killer Instinct (1994) | `kinst` | L1.5D (default), L1.4 |
| **UltraCombo 2** | Killer Instinct 2 (1996) | `kinst2` | L1.4 |

Both are one program. It runs the arcade games' own code, translated to C
and compiled for your Amiga's PowerPC, with the board around it emulated: the
Midway DCS sound board and the IDE hard disk. On top come the things a home
version needs: shaders and CRT looks, rebindable controls and gamepads, save
states, rewind, run-ahead and training mode.

This repository is upstream's code with the AmigaOS 4 changes on top. The
Windows and Linux manual is [README-PC.md](README-PC.md); the menu, controls
and features it describes work the same here.

**No game files are included.** You need your own copies of the arcade
games' files: the ROMs and the hard disk image (CHD) of MAME's sets.

## Requirements

- AmigaOS 4.1 Final Edition
- clib4.library 2.5 or newer (the archive includes it, and an
  `Install-clib4` script)
- SDL2 and Mesa with a hardware 3D driver (OpenGL 2.1)
- about 50 MB of disk space for the program and its compiler, and more for
  each game's compiled code

It has been tested on an AmigaOne X5000/20.

## Setup

1. Unpack the archive and copy the `UltraCombo` drawer anywhere.
2. Double-click `Install-clib4` in it. It installs clib4.library into
   `LIBS:` when your system has none. When your system has version 2.4 or
   older it offers to replace it, keeping the old one as
   `LIBS:clib4.library.bak`. A newer version is left alone.
3. Put the files of one game or both in the `run` drawer inside it, the files
   of MAME's sets as they come:

**Killer Instinct** (`kinst`):

- `ki-l15d.u98`: boot ROM, version L1.5D; `ki-l14.u98` (L1.4) is optional
- `u10-l1` … `u13-l1`, `u33-l1` … `u36-l1`: sound ROMs
- `kinst.chd`: the hard disk

**Killer Instinct 2** (`kinst2`):

- `ki2-l14.u98`: boot ROM, version L1.4
- `ki2_l1.u10` … `ki2_l1.u13`, `ki2_l1.u33` … `ki2_l1.u36`: sound ROMs
- `kinst2.chd`: the hard disk

The two games' file names don't clash. A CHD can also sit in a drawer named
after its set (`run/kinst/kinst.chd`, `run/kinst2/kinst2.chd`), the way MAME
keeps it. A raw disk image (`kinst.raw`, `kinst2.raw`, from `chdman
extractraw`) works too, and is used if both are there. Each game's file
paths can also be set in its settings file (`ki1.ini`, `ki2.ini`).

The disk images are only ever read. A game's settings, audits and high
scores (the first 32 KB of its disk) go to `saves/<boot ROM>.settings`, one
file per game version.

### Checking your files

These are the files of MAME's `kinst` and `kinst2` sets (the dumps MAME
lists as good). At startup the program compares your files with them and
warns, naming the file, if one doesn't match. To check them yourself use any
MD5 or SHA1 tool, or a ROM manager on another computer. Every ROM is 524,288
bytes.

**Killer Instinct:**

| File | What | MD5 | SHA1 |
|---|---|---|---|
| `ki-l15d.u98` | boot ROM, L1.5D (default) | `6a63e4bbdef8ea9f0d26f7244341ca08` | `607394d4ba1713f38c2cb5159303cace9cde991e` |
| `ki-l14.u98` | boot ROM, L1.4 (optional) | `aff07bdb5bf4763bf81e243077cf9761` | `07254f20707377f7195e64675eb6458e663c1a9a` |
| `u10-l1` | sound | `9ee2b2cdda7ede8811a57507ef61e07b` | `810d455df8f385d76143e9d7d048f2b555ff8bf0` |
| `u11-l1` | sound | `bce2d8cd20e94d4406c19fd55d798946` | `0595909cb667c38ac7c8c7bd0646b28899e27777` |
| `u12-l1` | sound | `14bb46cef4884f8df5df1fa985e6d3bf` | `7a8ee405c118fd176b66353fa7bfab888cc63cd2` |
| `u13-l1` | sound | `ca0904ee517845eed5509426cf5d8560` | `ea4d1f153eb284f1bcfc5295fbce316bba6083f4` |
| `u33-l1` | sound | `da9e7f5f70320b51e6fdc23e9337484c` | `b22e365bc8d58a80eaac226be14b4bb8d9a04844` |
| `u34-l1` | sound | `207395792342705bea307ecb321a95bf` | `ee439f5162a2b3379d3f802328017bb3c68547d2` |
| `u35-l1` | sound | `a1758b43b42b32c25c770dc3ac7badc3` | `48c4c954ac9db648f28ad64f9845e19ec432eec3` |
| `u36-l1` | sound | `57b73bec5d0e8c90d8898e102ce4066b` | `cc78070cc41701e9a91fde5cfbdc7e1e83354854` |
| `kinst.raw` | disk, freshly extracted | `6d4c2f152c9a18ab3a9b05b8804306a8` | `a37a2c5e52ea936a715210d237874dd573bb002f` |

**Killer Instinct 2:**

| File | What | MD5 | SHA1 |
|---|---|---|---|
| `ki2-l14.u98` | boot ROM, L1.4 | `8681c9d373394b17f3499e8902055dab` | `aa7a2a9d72a47dd0ea2ee7b2776b79288060b179` |
| `ki2_l1.u10` | sound | `fa0c7f9dc7ee0995913a4769996a7d80` | `acfc9460cd5df01403b7f00b2f68c2a8734ad6d3` |
| `ki2_l1.u11` | sound | `dc87ed16f9d95cb0aa0ea0117ef4be09` | `fe7fc78f1c60b15f2bbdc4c455f55cdf30f48ed4` |
| `ki2_l1.u12` | sound | `0b034258a8561ac4bfa339a781777c4a` | `9997a83432cb720f65b40a8af46f31a5d0d16d8e` |
| `ki2_l1.u13` | sound | `6d42f7de396c7f9eb760e51af4fcdca2` | `7ff164fc2f079d039921594be92208973d43aa03` |
| `ki2_l1.u33` | sound | `aae93e81ac881c56d0aecab2f59c8797` | `0ab6dbfb76e9fa2db072e287864ad1f9d514dd9b` |
| `ki2_l1.u34` | sound | `116cbfd189879a3a601f1f7ccb64285c` | `48456a7b6592c40bc9c664dcd2ee2cfd91942811` |
| `ki2_l1.u35` | sound | `ec3103d67a528412da9cb91a2729df65` | `24a3ff009c8a7f5a0bfcb198b8dcb5df365770d3` |
| `ki2_l1.u36` | sound | `a03144702e28a9e89e50c5a377cb47b3` | `0fca72c40067034939b984b4bf32972a5a6c26af` |
| `kinst2.raw` | disk, freshly extracted | `2563b089b316f2c8636d78af661ac656` | `ab0242233d2eaf9d907abe246a54e09a8a2561a5` |

The raw disk checksums are for an image straight from the CHD; one that
another program has written to no longer matches. To check a disk, check the
CHD instead. A CHD file's own MD5 depends on the chdman version that made it,
so compare the SHA1 that `chdman info -i FILE` prints as "SHA1" (the one MAME
uses):

| CHD | SHA1 (from `chdman info`) | MD5 of MAME's current file |
|---|---|---|
| `kinst2.chd` | `e7c9291b4648eae0012ea0cc230731ed4987d1d5` | `5970ca942c0c7c5f62f651bf93e15dc5` |
| `kinst.chd` | `81d833236e994528d1482979261401b198d1ca53` | `a542547abdff0a28df440c3a4d1cfdde` |

## Starting

Double-click **UltraCombo** for Killer Instinct, or **UltraCombo 2** for
Killer Instinct 2. Each icon chooses its game with its `GAME` tooltype
(`GAME=ki1` or `GAME=ki2`); both start the program `UltraCombo-bin`, which
must stay in the same drawer. Menu → **Change game** switches to the other
game.

From a Shell, in the UltraCombo drawer:

    UltraCombo-bin --game ki2 [--windowed]

Without `--game` it asks which game to play when both are installed, and
starts the one there is otherwise. The files can also be given with `--rom
FILE`, `--sound DRAWER` and `--disk FILE`. Any setting can be given for one
session, e.g. `--set video.filter=crt`; `UltraCombo-bin --help` lists every
option.

### The first start

The first time you play each game, and each version of it, the program shows
"PREPARING THE GAME FOR THIS AMIGA": it boots your game files on its
interpreter until the game has loaded its code, snapshots that code,
translates it to C, along with the sound board's DSP program from the sound
ROMs, and compiles it into a native module with the gcc in `tools/gcc`. That
takes about 12 to 13 minutes on an X5000, once; the module is kept in the
`cache` drawer, and a new one is made if the game files change.

The compiler runs at a low priority (-5), so the rest of the system stays
responsive meanwhile. If it isn't there, or fails, the game runs on the
interpreter, which is far too slow to play, with a warning; see `build.log`
in `cache/src-*/`. If an `SDK:` assign is present, its gcc is used when
`tools/gcc` is missing.

### Where files go

Settings (`ki1.ini`, `ki2.ini`), the games' saves (`saves/`), screenshots,
save states, the cache and the logs (`ki1.log`, `ki2.log`, when started from
Workbench) are written in the UltraCombo drawer when it is writable, else in
SDL's user data folder. The game files are looked for in the current drawer,
the program's drawer, its `run` drawer, and the `run` drawer of the data
folder.

## Controls

| Action | Player 1 | Player 2 |
|---|---|---|
| Move | Arrow keys | I J K L |
| Quick / Medium / Fierce punch | A S D | T Y U |
| Quick / Medium / Fierce kick | Z X C | G H B |
| Start | 1 | 2 |
| Coin | 5 | 6 |

The games run in **free play** by default. Gamepads work through SDL and
AmigaInput; they haven't been tested on AmigaOS yet.

| Hotkey | |
|---|---|
| Esc or F1 | Menu |
| F5 / F7 | Save / load state in the current slot |
| F6 | Next state slot (1-9) |
| Backspace (hold) | Rewind |
| Tab (hold) | Fast-forward |
| P | Pause |
| F11 or Alt+Enter | Fullscreen |
| F12 | Screenshot to `screenshots/` (PNG) |
| F10 | Frame rate and emulation time |
| = / - / M | Volume up / down / mute |

All the keys can be changed in Menu → Controls. README-PC.md lists the rest
of the hotkeys and describes the menu, graphics, training mode and save
states.

To quit, close the window, choose Quit in the menu, press Ctrl-C in the Shell
it was started from, or send `QUIT` to its ARexx port.

The program's version is in the menu's title, in the first line of the log,
and in `Version UltraCombo-bin`. Please give it when you report a problem.

## ARexx

Each game opens an ARexx port: `ULTRACOMBO` for Killer Instinct and
`ULTRACOMBO2` for Killer Instinct 2 (with `.1`, `.2` … added when one of
that name is already open). For example:

    rx "ADDRESS ULTRACOMBO2 'VERSION'"

With `OPTIONS RESULTS`, the commands marked with a result return it in
`RESULT`.

| Command | |
|---|---|
| `QUIT` | Quit |
| `CLOSE` | Quit, as the window's close gadget does |
| `PAUSE` / `RESUME` | Pause / resume the game |
| `RESET` | Reset the game |
| `SAVESTATE [n]` / `LOADSTATE [n]` | Save / load a state, in slot n (1-9) or the current slot; result: the slot |
| `SLOT [n]` | Choose the state slot; result: the slot |
| `SCREENSHOT` | Save a screenshot |
| `FULLSCREEN [ON\|OFF]` | Fullscreen on, off, or toggle |
| `MUTE [ON\|OFF]` | Mute on, off, or toggle |
| `VOLUME [n]` | Set the volume (0-100); result: the volume |
| `MENU` | Open or close the menu |
| `SHOW` | Bring the window to the front |
| `GAME` | Result: `ki1` or `ki2` |
| `STATUS` | Result: `running` or `paused` |
| `FRAME` | Result: the number of frames run |
| `VERSION` | Result: the product and version |
| `HELP` | Result: the list of commands |

`PAUSE`, `RESET` and `LOADSTATE` fail with return code 5 during netplay; an
unknown command or a bad slot returns 10.

## Known issues

- In a large window the X5000 runs the game below full speed; fullscreen
  (F11), or a smaller window, keeps up better. F10 shows the frame rate.
- Save states and netplay work only between big-endian machines: they are
  not compatible with the Windows and Linux versions.

## Building

Cross-compiled with the AmigaOS 4 SDK's `ppc-amigaos-gcc` (AmigaLabs
adtools, gcc 15) and clib4, against SDL2 and Mesa for clib4 installed in the
SDK's `local` folder:

    git fetch --tags https://github.com/thefixinhixon/UltraCombo
    make amigaos4                 # -> dist/amigaos4/UltraCombo-bin
    make amigaos4 OS4_LOCAL=/path/to/SDK/local

Upstream's tags give UltraCombo's version (`1.2.8`), which the program prints at
the start; without them it is the commit's ID. `$VER`, for AmigaOS's `Version`
command, is `1.` and the number of commits. The program contains no game code: it builds that at first
launch with a native gcc, shipped in the archive as `tools/gcc` (`bin/gcc`,
`libexec/gcc/ppc-amigaos/15.3.0/cc1`, `ppc-amigaos/bin/as` and `ld`,
`lib/gcc/ppc-amigaos/15.3.0/libgcc.a`). That gcc is built from AmigaLabs
adtools; `tools/amigaos4/native-gcc/` holds the exact source commits, the
build scripts and the patch binutils needs.

Never share a build made with `make recomp` (README-PC.md, "Building"): it
contains game code.

## Thanks

To **thefixinhixon** for UltraCombo, and to everyone thanked in
README-PC.md. To AmigaLabs for clib4 and adtools.

## Licence

UltraCombo is MIT-licensed (`LICENSE`). That covers this project's own code
only: the games, their code and their data belong to their owners, and you
need your own copies. Killer Instinct is a trademark of its owners; this
project is not affiliated with or endorsed by them. Bundled third-party parts
keep their licences: see README-PC.md, "Licence".

The AmigaOS 4 archive also contains:

- gcc and binutils (`tools/gcc`): GNU GPL version 3; `libgcc.a`: GNU GPL
  version 3 with the GCC Runtime Library Exception. The source commits, build
  scripts and patch are in `tools/amigaos4/native-gcc/`.
- clib4.library: BSD 3-Clause, with parts under other licences; see
  https://github.com/AmigaLabs/clib4

## Gifts

The AmigaOS 4 port of UltraCombo is free. If you would like to send a gift,
please use [paypal.me/derfsss](https://paypal.me/derfsss).

Thank you.
