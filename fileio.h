#ifndef FILEIO_H
#define FILEIO_H

#include "globals.h"

#define SAVE_FILE "savegame.dat"

// Save all game state to savegame.dat
void saveGame();

// Load game state from savegame.dat
// Returns 1 on success, 0 on failure
int loadGame();

// Returns 1 if a save file exists
int saveFileExists();

// Delete the save file (called when game ends)
void deleteSaveFile();

#endif // FILEIO_H
