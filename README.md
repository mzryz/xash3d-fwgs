# Half-Life for SGI IRIX (Xash3D FWGS)

*Half-Life* (Valve, 1998) running natively on an SGI Octane, with sound and saved games. It is based on the
[Xash3D FWGS](https://github.com/FWGS/xash3d-fwgs) engine.

**This wouldn't have been possible without [Xav101](https://github.com/Xav101)**, who brought the engine to IRIX, **or
without [SGUG-RSE](https://github.com/sgidevnet/sgug-rse)** and everyone who contributed to it, above all to its SDL2.
See [Thanks](#thanks).

> **This is a beta.** Only the first part of the game has been played, all on one machine. Save often, and please
> [report what goes wrong](https://github.com/mzryz/xash3d-fwgs/issues).

It is an unofficial fan port, not made or supported by Valve or the Xash3D FWGS project. Please report problems here
and not to them. **The game's own files aren't included**, so you need your own copy.

The work is in the branch `irix`. The original readme is [README-xash3d.md](README-xash3d.md).

## Install the package

Get the `.tardist` file from the [releases page](https://github.com/mzryz/xash3d-fwgs/releases).

It needs:

- **IRIX 6.5** with OpenGL graphics
- the `valve` folder from **your own copy of Half-Life**, for example from Steam

Nothing else has to be installed. It has only been tried on an Octane with 400 MHz R12000 processors and V12 graphics,
IRIX 6.5.30. There it runs at about 25 to 35 pictures a second in the large outdoor areas at 1024x768. Expect it to be
slow on less than that.

1. Open the file with Software Manager, or install it as root with `inst -a -f` and the file's name.

2. Copy the whole `valve` folder to one of these places.

   **Only for you**, in your home folder:

       mkdir -p ~/.local/share/xash3d
       cp -r valve ~/.local/share/xash3d

   **For everyone who uses the machine**, as root:

       cp -r valve /usr/local/games/xash3d
       chmod -R a+rX /usr/local/games/xash3d/valve

   If it's already somewhere else, start the game once with `HL` set to the folder that *contains* `valve`, and it
   remembers that: `env HL=/usr/games/half-life /usr/local/bin/xash3d`

3. Log out of the desktop and in again. Then choose **Find > Games** on the Toolchest and open **Half-Life**, or type
   `/usr/local/bin/xash3d` in a terminal.

It starts in a window. Other sizes and the whole screen are in the game's menu, under Configuration > Video > Video
modes. Settings and saved games are in `~/.local/share/xash3d/valve`, and the log is
`~/.local/share/xash3d/xash3d.log`. To remove the program, type `versions remove xash3d` as root. That leaves your
saved games and the game's files.

## What was changed for IRIX

Most of the big-endian work was already in Xash3D FWGS, from Xav101 and its developers. This branch adds:

- Fixes for big-endian machines: characters' animations from separate files, lightning between two objects, pictures
  with palettes, names in the save menu.
- Its own `snprintf` family, as IRIX's differs from C99.
- Faster water and models on SGI's OpenGL, and no more freeze of up to a few seconds when a map starts.
- No repeated sound while a map loads, and a clean exit from the whole screen.

Not tested yet: multiplayer, Opposing Force, Blue Shift and other mods (they need their own game code), and other
machines than the Octane.

## Thanks

This port stands on the work of others:

- **[Xav101](https://github.com/Xav101)** made the first IRIX port of the engine in 2023 and carried on from there: the
  build on IRIX, big-endian support, and safe access to unaligned data in both the engine and the game code. This branch
  started from that work.
- **Big-endian support** in the engine and the game code is also the work of Alibek Omarov, IntriguingTiles, Max Parry
  and Demine. Without it, none of the game's files could be read on an SGI.
- **[SGUG-RSE](https://github.com/sgidevnet/sgug-rse) and all its contributors** gave IRIX a modern compiler, Python and
  hundreds of libraries. The port is built with it, and the package includes some of its libraries.
- **SDL2 for IRIX** gives the game its window, sound, keyboard and mouse. The version used here is DominBear's IRIX
  port, packaged for SGUG-RSE by flexi0n. Before that came the SDL2 patches by HAL, Erno and Axatax.
- **[Flying With Gauss](https://github.com/FWGS)** and Unkle Mike made Xash3D, and Valve made Half-Life.

## Build it yourself

This needs GCC 9, Python 3, SDL2 and FreeType from [SGUG-RSE](https://github.com/sgidevnet/sgug-rse). The engine and
the game code are built separately, next to each other:

    git clone --recursive -b irix https://github.com/mzryz/xash3d-fwgs.git
    git clone --recursive -b irix https://github.com/mzryz/hlsdk-portable.git

In `sh`:

    PATH=/usr/sgug/bin:/usr/bsd:/usr/bin:/bin:/usr/sbin:/sbin
    LD_LIBRARYN32_PATH=/usr/sgug/lib32:/usr/lib32
    CC=gcc CXX=g++
    export PATH LD_LIBRARYN32_PATH CC CXX
    cd xash3d-fwgs
    python3 ./waf configure -T release --disable-werror --enable-bundled-deps
    python3 ./waf build
    cd ../hlsdk-portable
    python3 ./waf configure -T release
    python3 ./waf build

`scripts/irix/package` in `xash3d-fwgs` then makes the package. It needs SGI's `inst_dev`.

To play without the package, put SGI's libraries first when starting: `LD_LIBRARYN32_PATH=.:/usr/lib32:/usr/sgug/lib32`.

## Licences

The engine is under the GNU General Public License, version 3 or later. The game code in
[hlsdk-portable](https://github.com/mzryz/hlsdk-portable) is under Valve's Half-Life 1 SDK licence, which only allows
giving it away for free. The package's other parts are listed in [NOTICES.txt](scripts/irix/NOTICES.txt).
