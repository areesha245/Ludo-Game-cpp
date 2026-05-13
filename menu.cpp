#include "menu.h"
#include <cstring>

// ─── clearScreen ─────────────────────────────────────────────────────────────
static void clearScreen() {
    system("cls"); // Only used in menus (not the game loop)
}

// ─── printBanner ─────────────────────────────────────────────────────────────
static void printBanner() {
    setColor(COLOR_LTCYAN);
    cout << "  =====================================================\n";
    cout << "  ||                                                 ||\n";
    cout << "  ||          L U D O   G A M E                      ||\n";
    cout << "  ||         2-Player Console Edition                ||\n";
    cout << "  ||                                                 ||\n";
    cout << "  =====================================================\n";
    resetColor();
}

// ─── showMenu ─────────────────────────────────────────────────────────────────
int showMenu() {
    clearScreen();
    printBanner();
    cout << "\n";

    setColor(COLOR_BRIGHT_WHITE);
    cout << "  MAIN MENU\n";
    cout << "  ---------\n\n";

    setColor(COLOR_LTGREEN);
    cout << "  [1] New Game\n";

    int hasSave = saveFileExists();
    if (hasSave) {
        setColor(COLOR_YELLOW);
        cout << "  [2] Resume Game\n";
    }

    setColor(COLOR_LTRED);
    cout << "  [" << (hasSave ? "3" : "2") << "] Quit\n\n";

    setColor(COLOR_BRIGHT_WHITE);
    cout << "  Enter choice: ";
    cout.flush();

    int choice;
    while (true) {
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            setColor(COLOR_LTRED);
            cout << "  Invalid! Enter choice: ";
            cout.flush();
            continue;
        }
        cin.ignore(1000, '\n');

        if (!hasSave && choice == 2) {
            // Map [2]=Quit when no save
            choice = 3;
        }

        if (choice == 1 || choice == 3) break;
        if (choice == 2 && hasSave) break;

        setColor(COLOR_LTRED);
        cout << "  Invalid! Enter choice: ";
        cout.flush();
    }

    return choice;
}

// ─── getPlayerNames ──────────────────────────────────────────────────────────
void getPlayerNames() {
    clearScreen();
    printBanner();
    cout << "\n";

    setColor(COLOR_BRIGHT_WHITE);
    cout << "  PLAYER NAMES\n";
    cout << "  ------------\n\n";

    // Flush any leftover '\n' from previous cin >> calls
    cin.sync();
    cin.clear();

    setColor(COLOR_LTRED);
    cout << "  Player 1 (Red)    name: ";
    cout.flush();
    resetColor();
    cin.getline(playerName[P1], 29);
    if (strlen(playerName[P1]) == 0) strcpy(playerName[P1], "Player1");

    setColor(COLOR_YELLOW);
    cout << "  Player 2 (Yellow) name: ";
    cout.flush();
    resetColor();
    cin.getline(playerName[P2], 29);
    if (strlen(playerName[P2]) == 0) strcpy(playerName[P2], "Player2");

    setColor(COLOR_LTGREEN);
    cout << "\n  Welcome, ";
    setColor(COLOR_LTRED);  cout << playerName[P1];
    setColor(COLOR_LTGREEN); cout << " and ";
    setColor(COLOR_YELLOW); cout << playerName[P2];
    setColor(COLOR_LTGREEN); cout << "!\n";
    resetColor();
    Sleep(1200);
}

// ─── showWinner ───────────────────────────────────────────────────────────────
void showWinner(int player) {
    clearScreen();

    int col = (player == P1) ? COLOR_LTRED : COLOR_YELLOW;

    setColor(col);
    cout << "\n\n";
    cout << "  ****************************************************\n";
    cout << "  *                                                  *\n";
    cout << "  *          C O N G R A T U L A T I O N S !        *\n";
    cout << "  *                                                  *\n";
    cout << "  *   ";
    setColor(COLOR_BRIGHT_WHITE);
    // Center the name in ~44 chars
    char msg[80];
    strcpy(msg, playerName[player]);
    strcat(msg, "  WINS THE GAME!");
    int pad = (44 - (int)strlen(msg)) / 2;
    for (int i = 0; i < pad; i++) cout << " ";
    cout << msg;
    for (int i = 0; i < pad; i++) cout << " ";
    setColor(col);
    cout << "   *\n";
    cout << "  *                                                  *\n";
    cout << "  ****************************************************\n\n";

    setColor(COLOR_LTGREEN);
    cout << "  Final Scores:\n";
    setColor(COLOR_LTRED);
    cout << "    " << playerName[P1] << " (Red):    " << score[P1] << "/4 tokens finished\n";
    setColor(COLOR_YELLOW);
    cout << "    " << playerName[P2] << " (Yellow): " << score[P2] << "/4 tokens finished\n\n";

    soundWin();

    setColor(COLOR_BRIGHT_WHITE);
    cout << "  Press ENTER to return to main menu...";
    cin.ignore(1000, '\n');
    cin.get();

    resetColor();
}

// ─── showInstructions ────────────────────────────────────────────────────────
void showInstructions() {
    clearScreen();
    setColor(COLOR_LTCYAN);
    cout << "  ─── HOW TO PLAY ─────────────────────────────────────\n\n";

    setColor(COLOR_BRIGHT_WHITE);
    cout << "  * Roll a 6 to bring a token out of Home Base.\n";
    cout << "  * Rolling 6 gives an extra turn.\n";
    cout << "  * Land on opponent's token to capture it (send to Home).\n";
    cout << "  * Safe squares (";
    setColor(COLOR_LTGREEN); cout << "\xF7";
    setColor(COLOR_BRIGHT_WHITE); cout << ") protect tokens from capture.\n";
    cout << "  * First to move all 4 tokens to center wins!\n\n";
    cout << "  * During your turn press S then ENTER to save the game.\n\n";

    setColor(COLOR_GRAY);
    cout << "  Token display:  ";
    setColor(COLOR_LTRED);   cout << "R1 R2 R3 R4 ";
    setColor(COLOR_GRAY);    cout << "= Red tokens   |  ";
    setColor(COLOR_YELLOW);  cout << "Y1 Y2 Y3 Y4 ";
    setColor(COLOR_GRAY);    cout << "= Yellow tokens\n\n";

    setColor(COLOR_BRIGHT_WHITE);
    cout << "  Press ENTER to continue...";
    cin.ignore(1000, '\n');
    cin.get();

    resetColor();
}
