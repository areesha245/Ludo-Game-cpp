#ifndef MENU_H
#define MENU_H

#include "globals.h"
#include "utils.h"
#include "fileio.h"

// Show main menu and return choice:
//  1 = New Game
//  2 = Resume (load) Game  (only shown if save exists)
//  3 = Quit
int showMenu();

// Read both player names
void getPlayerNames();

// Display winner screen with animation
void showWinner(int player);

// Show instructions screen
void showInstructions();

#endif // MENU_H
