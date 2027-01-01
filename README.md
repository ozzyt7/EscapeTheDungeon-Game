# Escape The Dungeon 
A short command-line game written in C. When playing, it is recommended to full-screen the window to have the optimal experience viewing the game. 

# Requirements
- C compiler 

# Compilation 

Windows: Compile escapeTheDungeon_windows.c 

Linux/macOs: Compile escapeTheDungeon.c. 

When compiling, make sure to compile all .c files in their respective directories.

Example using GCC on macOs:

gcc escapeTheDungeon.c player/player.c monster/monster.c upgrade/upgrade.c images/images.c -o game  

Then run the executable:

./game
