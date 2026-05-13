#ifndef BOARD_H
#define BOARD_H

#include "globals.h"
#include "utils.h"

// Initialize board[][] with characters for all zones
void initBoard();

// Draw the entire board to console (no system("cls") – uses gotoxy)
void drawBoard();

// Draw status bar below the board showing turn info / last event
void drawStatusBar(const char* message);

#endif // BOARD_H
