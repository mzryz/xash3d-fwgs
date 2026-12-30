Half-Life for SGI IRIX, with the Xash3D FWGS engine
BETA
===================================================

This is the program only.  You need your own copy of Half-Life for its files.

It's a beta.  Only the first part of the game has been played with it, on one machine.
Save often.

What you need
-------------
- IRIX 6.5 and graphics with OpenGL
- the "valve" folder of Half-Life, for example from Steam

Nothing else has to be installed.  It has only been tested on an Octane with 400 MHz
R12000 processors, V12 graphics and IRIX 6.5.30.  There it draws about 25 to 35 pictures
a second in the large outdoor areas at 1024x768.  Expect it to be slow on less than that.

Installing the game's files
---------------------------
Copy the whole "valve" folder.  Only for you, in your home folder:

    mkdir -p ~/.local/share/xash3d
    cp -r valve ~/.local/share/xash3d

Or for everyone, as root:

    cp -r valve /usr/local/games/xash3d
    chmod -R a+rX /usr/local/games/xash3d/valve

If it is somewhere else, start the game once in a terminal with HL set to the folder
that has "valve" in it.  It remembers that, and doesn't change anything there.  In csh
or tcsh:

    env HL=/where/it/is /usr/local/bin/xash3d

Playing
-------
Choose Find > Games on the Toolchest and open Half-Life.  If its icon looks like any
other program, log out and in again.  Or in a terminal:

    /usr/local/bin/xash3d

The first time it opens a 640x480 window.  Choose another size or the whole screen in
the game's menu, under Configuration > Video > Video modes.  The game remembers it.

Your settings and saved games are in .local/share/xash3d/valve in your home folder.
What the last run said is in .local/share/xash3d/xash3d.log, and the one before in
xash3d.log.old.

Removing it
-----------
    versions remove xash3d

This leaves the game's files that you copied, your settings and your saved games.

Source code and licences
------------------------
The engine is free software under the GNU General Public License, version 3 or later:
see COPYING3.txt.  The game code is under Valve's Half-Life 1 SDK licence, which only
allows giving it away for free: see LICENSE-HLSDK.txt.  There is no warranty.  Libraries
and other parts: see NOTICES.txt.

The source code, and where to report problems:

    https://github.com/mzryz/xash3d-fwgs
    https://github.com/mzryz/hlsdk-portable

Thanks
------
This wouldn't have been possible without:

- Xav101, who brought the engine to IRIX, and whose work this port started from
- Alibek Omarov, IntriguingTiles, Max Parry and Demine, for their work on big-endian
  support in the engine and the game code
- SGUG-RSE and all its contributors, for the compiler and libraries it's built with:
  https://github.com/sgidevnet/sgug-rse
- the people behind SDL2 for IRIX: DominBear, whose port is used here, flexi0n, who
  packaged it for SGUG-RSE, and HAL, Erno and Axatax, who made the earlier patches
- Flying With Gauss and Unkle Mike, who made Xash3D

This is an unofficial port by fans.  It is not made, supported or approved by Valve,
SGI or the Xash3D FWGS project.  Half-Life and related marks belong to their owners.
