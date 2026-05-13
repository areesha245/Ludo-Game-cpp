═══════════════════════════════════════════════════════════
  LUDO GAME – 2-Player Console Edition
  Programming Fundamentals Semester Project – Spring 2026
═══════════════════════════════════════════════════════════

HOW TO COMPILE
──────────────
Using MinGW g++ on Windows:

  g++ -o LudoGame.exe main.cpp board.cpp player.cpp menu.cpp fileio.cpp utils.cpp globals.cpp -lwinmm

Or simply:
  g++ -o LudoGame.exe *.cpp -lwinmm

Using Code::Blocks / Dev-C++:
  1. Create a new Empty Project.
  2. Add all .cpp and .h files to the project.
  3. In Project > Build Options > Linker Settings, add: winmm
  4. Build and Run.

HOW TO PLAY
───────────
  1. Run LudoGame.exe.
  2. Choose New Game or Resume Game from the menu.
  3. Enter player names (Player 1 = Red, Player 2 = Yellow).
  4. During your turn, press ENTER to roll the dice.
  5. Select which token to move when prompted.
  6. Press S + ENTER to save the game at any time during your turn.
  7. First player to get all 4 tokens to the center wins!

FILE STRUCTURE
──────────────
  main.cpp    – Main function and game loop
  board.cpp   – Board initialization and drawing
  player.cpp  – Dice rolling, token movement, capture, win logic
  menu.cpp    – Menus, player name input, winner screen
  fileio.cpp  – Save and load game state
  utils.cpp   – Console color, cursor, sound utilities
  globals.cpp – Global variable definitions

  (matching .h header files for each .cpp)

GAME RULES SUMMARY
──────────────────
  * Roll a 6 to move a token from Home Base onto the board.
  * Rolling 6 grants an extra turn.
  * Land on opponent's token to capture it (send back to Home Base).
  * Safe squares (★) protect tokens — no capture possible there.
  * Home path squares are also safe.
  * Need exact dice value to reach center finish (position 57).
  * First player with all 4 tokens finished WINS!

SOUND
─────
  Uses Windows Beep() – no external files needed.
  (Optional: add WAV files and use PlaySound() for better audio.)

═══════════════════════════════════════════════════════════
