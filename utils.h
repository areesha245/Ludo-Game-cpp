#ifndef UTILS_H
#define UTILS_H

#include "globals.h"

// Move console cursor to position (x=col, y=row)
void gotoxy(int x, int y);

// Set console text color
void setColor(int color);

// Reset console color to default
void resetColor();

// Play Beep sounds for various game events
void soundDiceRoll();
void soundTokenMove();
void soundCapture();
void soundSix();
void soundWin();

// Check if a given main-track position is a safe square
bool isSafeSquare(int pos);

#endif // UTILS_H
