#include "globals.h"

char  playerName[2][30]            = {"Player1", "Player2"};
int   tokenPos[2][4]               = {{-1,-1,-1,-1},{-1,-1,-1,-1}};
char  board[BOARD_SIZE][BOARD_SIZE];
int   score[2]                     = {0, 0};
int   currentPlayer                = 0;
int   diceValue                    = 0;
int   gameOver                     = 0;
int   extraTurn                    = 0;

// Red enters at 0, Yellow enters at 26
const int ENTRY_SQUARE[2]          = {0, 26};

// 8 universal safe squares evenly spaced (every 13 steps) + both entry squares
const int safeSqaures[10]          = {0, 8, 13, 21, 26, 34, 39, 47, 0, 26};
