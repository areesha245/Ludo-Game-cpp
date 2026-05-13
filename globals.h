#ifndef GLOBALS_H
#define GLOBALS_H

#define _CRT_SECURE_NO_WARNINGS
#pragma comment(lib, "winmm.lib")

#include <windows.h>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// ─── BOARD DIMENSIONS ───────────────────────────────────────────────────────
#define BOARD_SIZE   15

// ─── TOKEN POSITION CONSTANTS ───────────────────────────────────────────────
#define HOME_BASE    -1
#define TRACK_START   0
#define TRACK_END    51
#define HOME_PATH_START 52
#define HOME_PATH_END   56
#define FINISHED     57

// ─── PLAYER INDICES ──────────────────────────────────────────────────────────
#define P1  0   // Red
#define P2  1   // Yellow

// ─── CONSOLE COLOR CODES ────────────────────────────────────────────────────
#define COLOR_BLACK        0
#define COLOR_BLUE         1
#define COLOR_GREEN        2
#define COLOR_CYAN         3
#define COLOR_RED          4
#define COLOR_MAGENTA      5
#define COLOR_YELLOW_DARK  6
#define COLOR_WHITE        7
#define COLOR_GRAY         8
#define COLOR_LTBLUE       9
#define COLOR_LTGREEN      10
#define COLOR_LTCYAN       11
#define COLOR_LTRED        12
#define COLOR_LTMAGENTA    13
#define COLOR_YELLOW       14
#define COLOR_BRIGHT_WHITE 15

// ─── GLOBAL GAME STATE ──────────────────────────────────────────────────────
extern char  playerName[2][30];   // Player names
extern int   tokenPos[2][4];      // Token positions for each player
extern char  board[BOARD_SIZE][BOARD_SIZE]; // 15x15 visual board
extern int   score[2];            // Tokens finished
extern int   currentPlayer;       // 0 = P1 Red, 1 = P2 Yellow
extern int   diceValue;           // Last dice result
extern int   gameOver;            // 1 = game ended
extern int   extraTurn;           // 1 = player rolled 6

// ─── PLAYER STARTING SQUARES ON MAIN TRACK ──────────────────────────────────
// Red enters at track position 0, Yellow enters at track position 26
extern const int ENTRY_SQUARE[2];

// ─── SAFE SQUARES (8 universal + 2 starting squares) ────────────────────────
extern const int safeSqaures[10];

#endif // GLOBALS_H
