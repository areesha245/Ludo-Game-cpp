#ifndef PLAYER_H
#define PLAYER_H

#include "globals.h"
#include "utils.h"
#include "board.h"

// Roll dice with animation; returns value 1-6
int rollDice();

// Move token t of current player by diceValue steps
// Returns 1 on success, 0 if move is invalid
int moveToken(int player, int tokenIdx);

// Check if opponent's token is captured after player moved tokenIdx
// Sends captured token back to Home Base (-1)
void checkCapture(int player, int tokenIdx);

// Returns 1 if player has all 4 tokens finished (score == 4)
int checkWin(int player);

// Prompt current player to select which token to move
// Returns token index 0-3, or -1 if no valid move
int selectToken(int player, int dice);

// Returns 1 if player has at least one token that can legally move
int hasValidMove(int player, int dice);

// Convert relative token position to absolute track index
int getAbsolutePos(int player, int relPos);

#endif // PLAYER_H
