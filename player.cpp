#include "player.h"

// getAbsolutePos 
// Convert player-relative pos (0..51) to absolute track index 0..51
int getAbsolutePos(int player, int relPos) {
    if (relPos < 0 || relPos >= HOME_PATH_START) return relPos;
    return (ENTRY_SQUARE[player] + relPos) % 52;
}

// rollDice 
int rollDice() {
    soundDiceRoll();

    // Animated dice display
    gotoxy(0, 22);
    setColor(COLOR_YELLOW);

    int frames = 12;
    int tempVal = 0;
    for (int i = 0; i < frames; i++) {
        tempVal = (rand() % 6) + 1;
        cout << "  Rolling... [" << tempVal << "]  \r";
        cout.flush();
        Sleep(120);
    }

    // Final value
    int result = (rand() % 6) + 1;
    cout << "  Rolled: [" << result << "]     \n";
    resetColor();

    if (result == 6) soundSix();

    return result;
}

//canMoveToken 
// Returns 1 if token t of player can legally move with given dice
static int canMoveToken(int player, int t, int dice) {
    int pos = tokenPos[player][t];

    if (pos == FINISHED) return 0;

    if (pos == HOME_BASE) {
        return (dice == 6) ? 1 : 0;
    }

    // On main track or home path
    int newPos = pos + dice;

    // On home path
    if (pos >= HOME_PATH_START) {
        return (newPos <= FINISHED) ? 1 : 0;
    }
    if (newPos > 57) return 0; // overshoot

    return 1;
}

// hasValidMove 
int hasValidMove(int player, int dice) {
    for (int t = 0; t < 4; t++) {
        if (canMoveToken(player, t, dice)) return 1;
    }
    return 0;
}

// moveToken 
int moveToken(int player, int tokenIdx) {
    int t    = tokenIdx;
    int dice = diceValue;
    int pos  = tokenPos[player][t];

    if (!canMoveToken(player, t, dice)) return 0;

    if (pos == HOME_BASE) {
        // Roll of 6: place token on entry square (relative pos 0)
        tokenPos[player][t] = 0;
        soundTokenMove();
        return 1;
    }

    int newPos = pos + dice;

    if (pos < HOME_PATH_START) {
        // On main track
        if (newPos >= HOME_PATH_START) {
            // Token enters home path - newPos stays as 52..57
            tokenPos[player][t] = newPos;
        } else {
            // Normal move on main track - wrap if exceeds 51
            tokenPos[player][t] = newPos % 52;
        }
    } else {
        // Already on home path - move forward toward 57
        tokenPos[player][t] = newPos;
    }

    // Check if token reached center
    if (tokenPos[player][t] == FINISHED) {
        score[player]++;
    }

    soundTokenMove();
    return 1;
}

// checkCapture 
void checkCapture(int player, int tokenIdx) {
    int pos = tokenPos[player][tokenIdx];

    // Only capture on main track (0..51), not home path or center
    if (pos < TRACK_START || pos > TRACK_END) return;

    // Check if the absolute position is a safe square
    int absPos = getAbsolutePos(player, pos);
    if (isSafeSquare(absPos)) return;

    // Check opponent
    int opp = 1 - player;
    for (int t = 0; t < 4; t++) {
        int oppPos = tokenPos[opp][t];
        if (oppPos == HOME_BASE || oppPos >= HOME_PATH_START) continue;

        int oppAbs = getAbsolutePos(opp, oppPos);
        if (oppAbs == absPos) {
            // Capture! Send opponent's token home
            tokenPos[opp][t] = HOME_BASE;
            soundCapture();

            gotoxy(0, 23);
            setColor(COLOR_LTRED);
            cout << "  *** CAPTURE! " << playerName[opp]
                 << "'s token " << (t+1) << " sent back to Home Base! ***   \n";
            resetColor();
            Sleep(1200);
        }
    }
}

//  checkWin 
int checkWin(int player) {
    return (score[player] == 4) ? 1 : 0;
}

// selectToken 
int selectToken(int player, int dice) {
    // Build list of valid tokens
    int validTokens[4];
    int validCount = 0;

    for (int t = 0; t < 4; t++) {
        if (canMoveToken(player, t, dice)) {
            validTokens[validCount++] = t;
        }
    }

    if (validCount == 0) return -1;

    // If only one valid token, select automatically
    if (validCount == 1) {
        gotoxy(0, 23);
        setColor(COLOR_BRIGHT_WHITE);
        cout << "  Auto-selecting token " << (validTokens[0]+1) << "          \n";
        Sleep(600);
        return validTokens[0];
    }

    // Show valid options
    gotoxy(0, 23);
    setColor(COLOR_BRIGHT_WHITE);
    cout << "  Select token to move (";
    for (int i = 0; i < validCount; i++) {
        int t = validTokens[i];
        int pos = tokenPos[player][t];
        cout << (t+1);
        if (pos == HOME_BASE) cout << "[H]";
        else                  cout << "[" << pos << "]";
        if (i < validCount-1) cout << "/";
    }
    cout << "): ";
    cout.flush();

    // Clear input line buffer
    gotoxy(50, 23); // place cursor after prompt visually

    int choice = -1;
    while (true) {
        // Read from console line at row 23
        gotoxy(0, 24);
        setColor(COLOR_BRIGHT_WHITE);
        cout << "  Enter token number: ";
        cout.flush();

        int input;
        if (!(cin >> input)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue; // re-prompt
        }
        cin.ignore(1000, '\n');
        input--; // convert 1-based to 0-based

        // Validate
        bool found = false;
        for (int i = 0; i < validCount; i++) {
            if (validTokens[i] == input) { found = true; break; }
        }
        if (found) { choice = input; break; }

        gotoxy(0, 25);
        setColor(COLOR_LTRED);
        cout << "  Invalid choice! Try again.     \n";
        resetColor();
    }

    // Clear error line
    gotoxy(0, 25);
    cout << "                                   \n";

    return choice;
}
