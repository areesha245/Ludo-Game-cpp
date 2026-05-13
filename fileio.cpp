#include "fileio.h"
#include <cstdio>

// saveFileExists
int saveFileExists() {
    ifstream f(SAVE_FILE, ios::binary);
    return f.good() ? 1 : 0;
}

// saveGame 
void saveGame() {
    ofstream file(SAVE_FILE, ios::binary | ios::trunc);
    if (!file.is_open()) {
        cout << "\n  [ERROR] Could not open save file!\n";
        return;
    }

    // Write player names
    file.write(reinterpret_cast<char*>(playerName), sizeof(playerName));

    // Write token positions
    file.write(reinterpret_cast<char*>(tokenPos), sizeof(tokenPos));

    // Write scores
    file.write(reinterpret_cast<char*>(score), sizeof(score));

    // Write current player
    file.write(reinterpret_cast<char*>(&currentPlayer), sizeof(currentPlayer));

    // Write gameOver flag
    file.write(reinterpret_cast<char*>(&gameOver), sizeof(gameOver));

    file.close();

    cout << "\n  [SAVED] Game saved to " << SAVE_FILE << "\n";
    Sleep(800);
}

//  loadGame 
int loadGame() {
    ifstream file(SAVE_FILE, ios::binary);
    if (!file.is_open()) {
        cout << "\n  [ERROR] Could not open save file!\n";
        return 0;
    }

    file.read(reinterpret_cast<char*>(playerName), sizeof(playerName));
    file.read(reinterpret_cast<char*>(tokenPos),   sizeof(tokenPos));
    file.read(reinterpret_cast<char*>(score),       sizeof(score));
    file.read(reinterpret_cast<char*>(&currentPlayer), sizeof(currentPlayer));
    file.read(reinterpret_cast<char*>(&gameOver),   sizeof(gameOver));

    file.close();

    if (file.fail() && !file.eof()) {
        cout << "\n  [ERROR] Save file is corrupted!\n";
        return 0;
    }

    return 1;
}

//  deleteSaveFile
void deleteSaveFile() {
    remove(SAVE_FILE);
}
