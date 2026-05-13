#include "utils.h"

// CURSOR POSITIONING 
void gotoxy(int x, int y) {
    COORD coord = {0, 0};
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

//  COLOR SETTING
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)color);
}

void resetColor() {
    // 7 = Light Gray (default console), 15 = Bright White
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}

//SOUND EFFECTS (Method A – Beep) 
void soundDiceRoll() {
    // Rising tones simulating dice shake
    int freqs[] = { 300, 350, 400, 450, 500, 600, 700 };
    for (int i = 0; i < 7; i++) {
        Beep(freqs[i], 60);
    }
}

void soundTokenMove() {
    Beep(800, 100);
}

void soundCapture() {
    Beep(200, 400);
}

void soundSix() {
    Beep(1000, 150);
    Beep(1200, 150);
}

void soundWin() {
    // Victory fanfare: C5-E5-G5-C6
    Beep(523, 300);  // C5
    Beep(659, 300);  // E5
    Beep(784, 300);  // G5
    Beep(1047, 400); // C6
}

//  SAFE SQUARE CHECK 
bool isSafeSquare(int pos) {
    // Universal safe squares and both starting squares
    int safe[] = {0, 8, 13, 21, 26, 34, 39, 47};
    for (int i = 0; i < 8; i++) {
        if (pos == safe[i]) return true;
    }
    return false;
}
