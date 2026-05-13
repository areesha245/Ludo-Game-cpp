#include "board.h"
#include "player.h"
/*
  BOARD LAYOUT (15x15) 
 *
 *   Column:  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14
 *  Row 0:  [RH][RH][RH][RH][RH][ ][*][ ][BH][BH][BH][BH][BH]
 *  Row 1:  [RH][RH][RH][RH][RH][ ][ ][ ][BH][BH][BH][BH][BH]
 *  Row 2:  [RH][RH][RH][RH][RH][ ][ ][ ][BH][BH][BH][BH][BH]
 *  Row 3:  [RH][RH][RH][RH][RH][ ][ ][ ][BH][BH][BH][BH][BH]
 *  Row 4:  [RH][RH][RH][RH][RH][ ][ ][ ][BH][BH][BH][BH][BH]
 *  Row 5:  [ ] [ ] [ ] [ ] [ ] [R][ ] [B][ ] [ ] [ ] [ ] [ ]  (track row)
 *  Row 6:  [*] [ ] [ ] [ ] [ ] [R][C] [B][ ] [ ] [*] [ ] [ ]  (track row)
 *  Row 7:  [ ] [ ] [  CENTER  ] [R][CC][B][  CENTER  ] [ ] [ ] (middle)
 *  Row 8:  [ ] [ ] [ ] [ ] [ ] [Y][C] [G][ ] [ ] [ ] [*] [ ]  (track row)
 *  Row 9:  [ ] [ ] [ ] [ ] [ ] [Y][ ] [G][ ] [ ] [ ] [ ] [ ]  (track row)
 *  Row 10: [GH][GH][GH][GH][GH][ ][ ][ ][YH][YH][YH][YH][YH]
 */
// Encoding:
//   ' ' normal track
//   '*' safe track square
//   'R' Red home base
//   'Y' Yellow home base
//   'r' Red home path
//   'y' Yellow home path
//   'C' Center
//   'X' empty/off-board

static int TR[52]; // row
static int TC[52]; // col

static void buildTrackLookup() {
    // Full 52-square clockwise track path on the 15x15 board.
    int idx = 0;
    TR[idx]=6;  TC[idx]=1;  idx++; // 0 - Red entry/start
    TR[idx]=7;  TC[idx]=1;  idx++; // 1
    TR[idx]=8;  TC[idx]=1;  idx++; // 2
    // Segment B: row 8, cols 1..5 going RIGHT (bottom of left area... no)
    // Standard approach: outer ring
    TR[idx]=9;  TC[idx]=1;  idx++; // 3
    TR[idx]=10; TC[idx]=1;  idx++; // 4
    TR[idx]=11; TC[idx]=1;  idx++; // 5
    TR[idx]=12; TC[idx]=1;  idx++; // 6
    TR[idx]=13; TC[idx]=1;  idx++; // 7 - safe (pos 8 approx, use 7)
    TR[idx]=13; TC[idx]=2;  idx++; // 8 - SAFE
    TR[idx]=13; TC[idx]=3;  idx++; // 9
    TR[idx]=13; TC[idx]=4;  idx++; // 10
    TR[idx]=13; TC[idx]=5;  idx++; // 11
    TR[idx]=13; TC[idx]=6;  idx++; // 12
    TR[idx]=13; TC[idx]=7;  idx++; // 13 - SAFE (Yellow entry)
    TR[idx]=13; TC[idx]=8;  idx++; // 14 -- Yellow entry square (pos 26 in Yellow's view = pos 13+13)
    TR[idx]=13; TC[idx]=9;  idx++; // 15
    TR[idx]=13; TC[idx]=10; idx++; // 16
    TR[idx]=13; TC[idx]=11; idx++; // 17
    TR[idx]=13; TC[idx]=12; idx++; // 18
    TR[idx]=13; TC[idx]=13; idx++; // 19
    TR[idx]=12; TC[idx]=13; idx++; // 20
    TR[idx]=11; TC[idx]=13; idx++; // 21 - SAFE
    TR[idx]=10; TC[idx]=13; idx++; // 22
    TR[idx]=9;  TC[idx]=13; idx++; // 23
    TR[idx]=8;  TC[idx]=13; idx++; // 24
    TR[idx]=7;  TC[idx]=13; idx++; // 25
    TR[idx]=6;  TC[idx]=13; idx++; // 26 - Yellow entry (also safe)
    TR[idx]=5;  TC[idx]=13; idx++; // 27
    TR[idx]=4;  TC[idx]=13; idx++; // 28
    TR[idx]=3;  TC[idx]=13; idx++; // 29
    TR[idx]=2;  TC[idx]=13; idx++; // 30
    TR[idx]=1;  TC[idx]=13; idx++; // 31
    TR[idx]=1;  TC[idx]=12; idx++; // 32
    TR[idx]=1;  TC[idx]=11; idx++; // 33
    TR[idx]=1;  TC[idx]=10; idx++; // 34 - SAFE
    TR[idx]=1;  TC[idx]=9;  idx++; // 35
    TR[idx]=1;  TC[idx]=8;  idx++; // 36
    TR[idx]=1;  TC[idx]=7;  idx++; // 37
    TR[idx]=1;  TC[idx]=6;  idx++; // 38
    TR[idx]=1;  TC[idx]=5;  idx++; // 39 - SAFE
    TR[idx]=1;  TC[idx]=4;  idx++; // 40
    TR[idx]=1;  TC[idx]=3;  idx++; // 41
    TR[idx]=1;  TC[idx]=2;  idx++; // 42
    TR[idx]=1;  TC[idx]=1;  idx++; // 43
    TR[idx]=2;  TC[idx]=1;  idx++; // 44
    TR[idx]=3;  TC[idx]=1;  idx++; // 45
    TR[idx]=4;  TC[idx]=1;  idx++; // 46
    TR[idx]=5;  TC[idx]=1;  idx++; // 47 - SAFE
    TR[idx]=5;  TC[idx]=2;  idx++; // 48
    TR[idx]=5;  TC[idx]=3;  idx++; // 49
    TR[idx]=5;  TC[idx]=4;  idx++; // 50
    TR[idx]=5;  TC[idx]=5;  idx++; // 51
}


// Red home path
static const int redHomePath[5][2]    = {{7,2},{7,3},{7,4},{7,5},{7,6}};
// Yellow home path
static const int yellowHomePath[5][2] = {{7,12},{7,11},{7,10},{7,9},{7,8}};
// Center finish
static const int centerCell[2]        = {7,7};

// SAFE SQUARE POSITIONS
static const int SAFE_POS[] = {0, 8, 13, 21, 26, 34, 39, 47};
static const int SAFE_COUNT = 8;

static bool isTrackSafe(int pos) {
    for (int i = 0; i < SAFE_COUNT; i++)
        if (SAFE_POS[i] == pos) return true;
    return false;
}

void getTokenCell(int player, int pos, int &row, int &col) {
    if (pos == HOME_BASE) { row = -1; col = -1; return; }
    if (pos == FINISHED)  { row = centerCell[0]; col = centerCell[1]; return; }

    if (pos >= HOME_PATH_START && pos <= HOME_PATH_END) {
        int idx = pos - HOME_PATH_START; // 0..4
        if (player == P1) { row = redHomePath[idx][0];    col = redHomePath[idx][1]; }
        else               { row = yellowHomePath[idx][0]; col = yellowHomePath[idx][1]; }
        return;
    }

    // Main track convert actual position to board coordinates
    int absPos = getAbsolutePos(player, pos);
    row = TR[absPos];
    col = TC[absPos];
}

// initBoard
void initBoard() {
    buildTrackLookup();

    // Fill entire board with 'X' (off-board / empty)
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            board[r][c] = 'X';

    // ── Red home base
    for (int r = 0; r <= 5; r++)
        for (int c = 0; c <= 5; c++)
            board[r][c] = 'R';

    // Yellow home base
    for (int r = 9; r <= 14; r++)
        for (int c = 9; c <= 14; c++)
            board[r][c] = 'Y';

    //  Main track squares 
    for (int i = 0; i < 52; i++) {
        board[TR[i]][TC[i]] = isTrackSafe(i) ? '*' : ' ';
    }

    // Red home path
    for (int i = 0; i < 5; i++)
        board[redHomePath[i][0]][redHomePath[i][1]] = 'r';

    // Yellow home path 
    for (int i = 0; i < 5; i++)
        board[yellowHomePath[i][0]][yellowHomePath[i][1]] = 'y';

    // Center finish 
    board[centerCell[0]][centerCell[1]] = 'C';

}

//  drawBoard
void drawBoard() {
    // Move cursor to top-left without clearing (flicker-free)
    gotoxy(0, 0);

    // Column header 
    setColor(COLOR_GRAY);
    cout << "   ";
    for (int c = 0; c < BOARD_SIZE; c++) {
        cout.width(3);
        cout << c;
    }
    cout << "\n";

    //Border top 
    cout << "  +";
    for (int c = 0; c < BOARD_SIZE; c++) cout << "---";
    cout << "+\n";

    //  Rows 
    for (int r = 0; r < BOARD_SIZE; r++) {
        // Row label
        setColor(COLOR_GRAY);
        cout.width(2);
        cout << r << "|";

        for (int c = 0; c < BOARD_SIZE; c++) {
            char cell = board[r][c];

            // Check if a token is on this cell
            int tokenHere = 0;
            char tokenChar = ' ';
            int tokenColor = COLOR_WHITE;

            // Check P1 tokens
            for (int t = 0; t < 4; t++) {
                if (tokenPos[P1][t] == HOME_BASE) continue;
                int tr2, tc2;
                getTokenCell(P1, tokenPos[P1][t], tr2, tc2);
                if (tr2 == r && tc2 == c) {
                    tokenHere++;
                    tokenChar  = (char)('1' + t); // 1,2,3,4
                    tokenColor = COLOR_LTRED;
                }
            }
            // Check P2 tokens
            for (int t = 0; t < 4; t++) {
                if (tokenPos[P2][t] == HOME_BASE) continue;
                int tr2, tc2;
                getTokenCell(P2, tokenPos[P2][t], tr2, tc2);
                if (tr2 == r && tc2 == c) {
                    tokenHere++;
                    tokenChar  = (char)('1' + t);
                    tokenColor = COLOR_YELLOW;
                }
            }

            if (cell == 'R') {
                // Show R1..R4 in quadrants
                // quadrant mapping: token 0=(1,1), 1=(1,3), 2=(3,1), 3=(3,3) within the 5x5 home
                int qt[4][2] = {{1,1},{1,3},{3,1},{3,3}};
                bool drawn = false;
                for (int t = 0; t < 4; t++) {
                    if (tokenPos[P1][t] == HOME_BASE) {
                        if (r == qt[t][0] && c == qt[t][1]) {
                            setColor(COLOR_LTRED);
                            cout << " R" << (t+1);
                            drawn = true; break;
                        }
                    }
                }
                if (!drawn) {
                    setColor(COLOR_RED);
                    cout << "   ";
                }
                continue;
            }
            if (cell == 'Y') {
                // Yellow home base tokens in bottom-right 5x5 (rows 9..13, cols 9..13)
                int qt[4][2] = {{10,10},{10,12},{12,10},{12,12}};
                bool drawn = false;
                for (int t = 0; t < 4; t++) {
                    if (tokenPos[P2][t] == HOME_BASE) {
                        if (r == qt[t][0] && c == qt[t][1]) {
                            setColor(COLOR_YELLOW);
                            cout << " Y" << (t+1);
                            drawn = true; break;
                        }
                    }
                }
                if (!drawn) {
                    setColor(COLOR_YELLOW_DARK);
                    cout << "   ";
                }
                continue;
            }

            // Render cell
            if (cell == 'X') {
                // Off-board filler between home bases
                setColor(COLOR_GRAY);
                cout << "   ";
                continue;
            }

            if (tokenHere > 0) {
                setColor(tokenColor);
                if (tokenHere == 1) {
                    // Show single token
                    // Determine which player
                    bool isP1 = false;
                    char tch = ' ';
                    for (int t = 0; t < 4; t++) {
                        if (tokenPos[P1][t] == HOME_BASE) continue;
                        int tr2, tc2;
                        getTokenCell(P1, tokenPos[P1][t], tr2, tc2);
                        if (tr2 == r && tc2 == c) { isP1=true; tch=(char)('1'+t); break; }
                    }
                    if (isP1) {
                        setColor(COLOR_LTRED);
                        cout << " R" << tch;
                    } else {
                        for (int t = 0; t < 4; t++) {
                            if (tokenPos[P2][t] == HOME_BASE) continue;
                            int tr2, tc2;
                            getTokenCell(P2, tokenPos[P2][t], tr2, tc2);
                            if (tr2 == r && tc2 == c) { tch=(char)('1'+t); break; }
                        }
                        setColor(COLOR_YELLOW);
                        cout << " Y" << tch;
                    }
                } else {
                    setColor(COLOR_LTMAGENTA);
                    cout << " xx"; // multiple tokens stacked
                }
            } else {
                // Empty cell - color by type
                switch(cell) {
                    case '*':
                        setColor(COLOR_LTGREEN);
                        cout << " \xF7 "; // star-like symbol
                        break;
                    case 'r':
                        setColor(COLOR_LTRED);
                        cout << ">>>"; // red home path arrow
                        break;
                    case 'y':
                        setColor(COLOR_YELLOW);
                        cout << "<<<"; // yellow home path arrow
                        break;
                    case 'C':
                        setColor(COLOR_LTCYAN);
                        cout << "[C]";
                        break;
                    default: // ' ' normal track
                        setColor(COLOR_WHITE);
                        cout << " . ";
                        break;
                }
            }
        } // end col loop

        setColor(COLOR_GRAY);
        cout << "|\n";
    } // end row loop

    // Border bottom
    setColor(COLOR_GRAY);
    cout << "  +";
    for (int c = 0; c < BOARD_SIZE; c++) cout << "---";
    cout << "+\n";

    resetColor();
}

// drawStatusBar 
void drawStatusBar(const char* message) {
    // Status bar appears below the board (row ~19 on console)
    gotoxy(0, 19);

    // Clear line
    setColor(COLOR_BRIGHT_WHITE);
    cout << "                                                           \r";

    // Player indicator
    if (currentPlayer == P1) {
        setColor(COLOR_LTRED);
        cout << "[" << playerName[P1] << " - RED] ";
    } else {
        setColor(COLOR_YELLOW);
        cout << "[" << playerName[P2] << " - YELLOW] ";
    }

    setColor(COLOR_BRIGHT_WHITE);
    cout << message;

    if (diceValue > 0) {
        setColor(COLOR_YELLOW);
        cout << "  Dice: " << diceValue;
    }

    // Score
    gotoxy(0, 20);
    setColor(COLOR_BRIGHT_WHITE);
    cout << "Score -> ";
    setColor(COLOR_LTRED);
    cout << playerName[P1] << ": " << score[P1] << "/4  ";
    setColor(COLOR_YELLOW);
    cout << playerName[P2] << ": " << score[P2] << "/4  ";

    resetColor();
    cout << "\n";
}
