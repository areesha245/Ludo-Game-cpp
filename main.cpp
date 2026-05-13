/*
 *  LUDO GAME - 2-Player Console Edition
 *  Programming Fundamentals Semester Project - Spring 2026
 *
 *  Files:
 *    main.cpp    - main() and game loop
 *    board.cpp   - initBoard(), drawBoard(), drawStatusBar()
 *    player.cpp  - rollDice(), moveToken(), checkCapture(), checkWin(), selectToken()
 *    menu.cpp    - showMenu(), getPlayerNames(), showWinner(), showInstructions()
 *    fileio.cpp  - saveGame(), loadGame(), saveFileExists(), deleteSaveFile()
 *    utils.cpp   - gotoxy(), setColor(), resetColor(), sound functions, isSafeSquare()
 *    globals.cpp - global variable definitions
 *
 *  Headers:
 *    globals.h, utils.h, board.h, player.h, menu.h, fileio.h
 */

#include "globals.h"
#include "utils.h"
#include "board.h"
#include "player.h"
#include "menu.h"
#include "fileio.h"

// hideCursor 
static void hideCursor() {
    CONSOLE_CURSOR_INFO ci;
    ci.dwSize   = 1;
    ci.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

// initNewGame 
static void initNewGame() {
    for (int p = 0; p < 2; p++)
        for (int t = 0; t < 4; t++)
            tokenPos[p][t] = HOME_BASE;

    score[0]       = 0;
    score[1]       = 0;
    currentPlayer  = P1;
    diceValue      = 0;
    gameOver       = 0;
    extraTurn      = 0;
}

// clearInputLines 
static void clearInputLines() {
    for (int row = 22; row <= 26; row++) {
        gotoxy(0, row);
        cout << "                                                           ";
    }
}

// runGameLoop 
static void runGameLoop() {
    // Set console window title
    SetConsoleTitleA("Ludo Game - 2 Player Console Edition");
    hideCursor();

    // Initial board draw
    system("cls");//screen clear
    initBoard();
    drawBoard();
    drawStatusBar("Press ENTER to start your turn, or S+ENTER to save.");

    while (!gameOver) {
        // Prompt for action 
        gotoxy(0, 21);
        setColor(COLOR_BRIGHT_WHITE);

        if (currentPlayer == P1) {
            setColor(COLOR_LTRED);
            cout << "  " << playerName[P1] << "'s turn (RED)";
        } else {
            setColor(COLOR_YELLOW);
            cout << "  " << playerName[P2] << "'s turn (YELLOW)";
        }
        setColor(COLOR_BRIGHT_WHITE);
        cout << " - Press ENTER to roll (or S+ENTER to save): ";
        cout.flush();
        resetColor();

        // Read input
        char inputBuf[8] = {0};
        cin.getline(inputBuf, 7);
        // Check save request
        if (inputBuf[0] == 's' || inputBuf[0] == 'S') {
            saveGame();
            // Redraw after save message
            gotoxy(0, 0);
            drawBoard();
            drawStatusBar("Game saved. Press ENTER to continue.");
            continue;
        }

        // Roll dice 
        clearInputLines();
        diceValue = rollDice();
        extraTurn = (diceValue == 6) ? 1 : 0;

        // Redraw board with dice value visible
        gotoxy(0, 0);
        drawBoard();

        char statusMsg[80];

        // Check if any move is possible 
        if (!hasValidMove(currentPlayer, diceValue)) {
            // No valid move
            strcpy(statusMsg, "No valid moves. Turn passes.");
            drawStatusBar(statusMsg);
            Sleep(1200);
            // Switch player
            currentPlayer = 1 - currentPlayer;
            diceValue = 0;
            gotoxy(0, 0);
            drawBoard();
            drawStatusBar("Press ENTER to roll.");
            continue;
        }

        // Ask player to select token
        strcpy(statusMsg, "Choose a token to move.");
        drawStatusBar(statusMsg);

        int tokenIdx = selectToken(currentPlayer, diceValue);

        if (tokenIdx == -1) {
            // Should not happen (hasValidMove was true), but handle gracefully
            strcpy(statusMsg, "No moves available.");
            drawStatusBar(statusMsg);
            Sleep(1000);
            currentPlayer = 1 - currentPlayer;
            diceValue = 0;
            continue;
        }

        // Move token 
        int prevPos = tokenPos[currentPlayer][tokenIdx];
        moveToken(currentPlayer, tokenIdx);
        int newPos  = tokenPos[currentPlayer][tokenIdx];

        // Check capture 
        checkCapture(currentPlayer, tokenIdx);

        // Check win 
        if (checkWin(currentPlayer)) {
            gameOver = 1;

            // Final board draw
            gotoxy(0, 0);
            initBoard();
            drawBoard();
            drawStatusBar("GAME OVER!");

            deleteSaveFile();
            showWinner(currentPlayer);
            break;
        }

        //Build status message 
        if (newPos == FINISHED) {
            strcpy(statusMsg, "Token reached CENTER!");
        } else if (prevPos == HOME_BASE) {
            strcpy(statusMsg, "Token placed on board!");
        } else {
            strcpy(statusMsg, "Token moved.");
        }

        //Redraw board 
        clearInputLines();
        gotoxy(0, 0);
        initBoard();
        drawBoard();
        drawStatusBar(statusMsg);
        Sleep(400);

        // Switch player (unless extra turn from rolling 6) 
        if (extraTurn) {
            gotoxy(0, 0);
            drawBoard();
            drawStatusBar("Rolled 6! Extra turn!");
            Sleep(800);
        } else {
            currentPlayer = 1 - currentPlayer;
        }

        diceValue = 0;
        extraTurn = 0;  // Always reset — prevents stale extra-turn flag
        clearInputLines();

        char turnMsg[80];
        if (currentPlayer == P1) {
            strcpy(turnMsg, playerName[P1]);
            strcat(turnMsg, "'s turn (RED) - Press ENTER to roll.");
        } else {
            strcpy(turnMsg, playerName[P2]);
            strcat(turnMsg, "'s turn (YELLOW) - Press ENTER to roll.");
        }
        drawStatusBar(turnMsg);

    } // end game loop
}

// main
int main() {
    srand((unsigned int)time(NULL));
    // Set console code page to support extended ASCII
    SetConsoleOutputCP(437);

    bool running = true;
    while (running) {
        int menuChoice = showMenu();

        switch (menuChoice) {
        case 1: // New Game
            getPlayerNames();
            showInstructions();
            initNewGame();
            initBoard();
            runGameLoop();
            break;

        case 2: // Resume Game
            if (loadGame()) {
                initBoard(); // rebuild visual board
                setColor(COLOR_LTGREEN);
                system("cls");
                cout << "\n  Game loaded successfully!\n";
                setColor(COLOR_BRIGHT_WHITE);
                cout << "  Resuming: " << playerName[P1] << " (Red) vs "
                     << playerName[P2] << " (Yellow)\n";
                cout << "  Current turn: "
                     << ((currentPlayer == P1) ? playerName[P1] : playerName[P2]) << "\n";
                resetColor();
                Sleep(1500);
                runGameLoop();
            } else {
                setColor(COLOR_LTRED);
                cout << "\n  Failed to load game!\n";
                resetColor();
                Sleep(1000);
            }
            break;

        case 3: // Quit
            setColor(COLOR_LTCYAN);
            cout << "\n  Thanks for playing Ludo! Goodbye!\n\n";
            resetColor();
            running = false;
            break;
        }
    }

    return 0;
}
