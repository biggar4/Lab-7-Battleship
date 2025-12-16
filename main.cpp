/*
 Ethan Biggar
 Computer Science Fall 2025
 Due Date: 12/16
 Lab 7: Battleship
 Description: allows you to play the game battleship
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>
using namespace std;

// Constants
const int boardSize = 10;         // Size of the board (10x10)
const int numShips = 5;           // Total number of ships
const int maxCoords = 10;         // Maximum number of coordinates a ship can occupy
const int carrierLength = 5;      // Length of Carrier
const int battleshipLength = 4;   // Length of Battleship
const int cruiserLength = 3;      // Length of Cruiser
const int submarineLength = 3;    // Length of Submarine
const int destroyerLength = 2;    // Length of Destroyer

// Structs
struct Ship {
    string name;                  // Name of the ship
    int length;                   // Length of the ship
    int hits;                     // Number of times the ship has been hit
    int coordsX[maxCoords];       // X-coordinates occupied by the ship
    int coordsY[maxCoords];       // Y-coordinates occupied by the ship
    int coordCount;               // Number of coordinates currently occupied
};

// Function Declarations
void initBoard(char board[][boardSize]);
void displayBoard(char board[][boardSize], bool showShips);
bool canPlaceShip(char board[][boardSize], int x, int y, char dir, int length);
bool placeShip(char board[][boardSize], Ship &ship, int x, int y, char dir);
void placeComputerShips(char board[][boardSize], Ship ships[]);
void userPlaceShips(char board[][boardSize], Ship ships[]);
bool fireAtShip(char board[][boardSize], Ship ships[], int numShips, int x, int y, string &sunkShipName);
bool validShot(char guessBoard[][boardSize], int x, int y);
bool allShipsSunk(Ship ships[], int numShips);
int getValidNumber(string prompt, int min, int max);

// Main Program
int main() {
    // Seed the random number generator
    unsigned int seed = static_cast<unsigned int>(time(0));
    srand(seed);

    cout << "     | WELCOME TO THE BATTLESHIP GAME! |\n";
    cout << " | Sink the enemy fleet before they get you! |\n";

    // Boards
    char userBoard[boardSize][boardSize];
    char userGuessBoard[boardSize][boardSize];
    char computerBoard[boardSize][boardSize];
    char computerGuessBoard[boardSize][boardSize];

    // Ships for player and computer
    Ship userShips[numShips] = {
        {"Carrier", carrierLength, 0, {}, {}, 0},
        {"Battleship", battleshipLength, 0, {}, {}, 0},
        {"Cruiser", cruiserLength, 0, {}, {}, 0},
        {"Submarine", submarineLength, 0, {}, {}, 0},
        {"Destroyer", destroyerLength, 0, {}, {}, 0}
    };

    Ship computerShips[numShips] = {
        {"Carrier", carrierLength, 0, {}, {}, 0},
        {"Battleship", battleshipLength, 0, {}, {}, 0},
        {"Cruiser", cruiserLength, 0, {}, {}, 0},
        {"Submarine", submarineLength, 0, {}, {}, 0},
        {"Destroyer", destroyerLength, 0, {}, {}, 0}
    };

    bool playAgain = true;

    while (playAgain) {
        // Initialize boards
        initBoard(userBoard);
        initBoard(userGuessBoard);
        initBoard(computerBoard);
        initBoard(computerGuessBoard);

        // Reset ships
        for (int i = 0; i < numShips; ++i) {
            userShips[i].hits = 0;
            userShips[i].coordCount = 0;
            computerShips[i].hits = 0;
            computerShips[i].coordCount = 0;
        }

        cout << "\n=== BATTLESHIP GAME ===\n";
        cout << "\nYour empty grid:\n";
        displayBoard(userBoard, true);

        // Place ships
        cout << "\nPlace your ships (grid coordinates 1–" << boardSize << ").\n";
        userPlaceShips(userBoard, userShips);

        cout << "\nComputer placing ships...\n";
        placeComputerShips(computerBoard, computerShips);

        bool gameOver = false;

        // Main game loop
        while (!gameOver) {
            // Player turn
            bool playerTurnActive = true;
            while (playerTurnActive && !gameOver) {
                cout << "\n====== YOUR TURN ======\n";
                cout << "Options:\n1 - Fire\n2 - View your ship grid\n3 - Surrender\n";
                int choice = getValidNumber("Enter choice: ", 1, 3);

                if (choice == 2) {
                    cout << "\nYour ship grid:\n";
                    displayBoard(userBoard, true);
                    continue;
                }
                if (choice == 3) {
                    cout << "You surrendered! Computer wins.\n";
                    gameOver = true;
                    break;
                }

                cout << "\nYour guess grid (H=hit, M=miss):\n";
                displayBoard(userGuessBoard, false);

                int guessX = getValidNumber("Enter X (1-" + to_string(boardSize) + "): ", 1, boardSize);
                int guessY = getValidNumber("Enter Y (1-" + to_string(boardSize) + "): ", 1, boardSize);

                if (!validShot(userGuessBoard, guessX, guessY)) {
                    cout << "You already fired there! Try again.\n";
                    continue;
                }

                string sunkShipName = "";
                bool hit = fireAtShip(computerBoard, computerShips, numShips, guessX-1, guessY-1, sunkShipName);
                userGuessBoard[guessY-1][guessX-1] = hit ? 'H' : 'M';

                if (hit) {
                    cout << "HIT!\n";
                    if (!sunkShipName.empty()) cout << "You sunk the enemy " << sunkShipName << "!\n";
                    if (allShipsSunk(computerShips, numShips)) {
                        cout << "\nYOU WIN! Computer fleet destroyed.\n";
                        gameOver = true;
                        break;
                    }
                    cout << "You get to fire again because you hit!\n";
                } else {
                    cout << "MISS.\n";
                    playerTurnActive = false;
                }
            }

            if (gameOver) break;

            // Computer turn
            bool computerTurnActive = true;
            while (computerTurnActive && !gameOver) {
                cout << "\n====== COMPUTER'S TURN ======\n";
                int compX, compY;
                do {
                    compX = rand() % boardSize + 1;
                    compY = rand() % boardSize + 1;
                } while (!validShot(computerGuessBoard, compX, compY));

                string sunkShipName = "";
                bool hit = fireAtShip(userBoard, userShips, numShips, compX-1, compY-1, sunkShipName);
                computerGuessBoard[compY-1][compX-1] = hit ? 'H' : 'M';

                cout << "Computer fires at (" << compX << ", " << compY << ")  ";
                if (hit) {
                    cout << "HIT!\n";
                    if (!sunkShipName.empty()) cout << "Computer sunk your " << sunkShipName << "!\n";
                    if (allShipsSunk(userShips, numShips)) {
                        cout << "\nYOU LOST! Your fleet has been destroyed.\n";
                        gameOver = true;
                        break;
                    }
                    cout << "Computer hits and will fire again.\n";
                } else {
                    cout << "MISS.\n";
                    computerTurnActive = false;
                }
            }

            if (!gameOver) {
                cout << "\nYour ship grid:\n";
                displayBoard(userBoard, true);
            }
        }

        playAgain = getValidNumber("Do you want to play again?(1=yes 0=no) ", 0, 1);
    }

    cout << "Thanks for playing Battleship!\n";
    return 0;
}

// Helper functions

/*
Precondition: board is a 2D array with the size of boardSize by boardSize
Postcondition: board is filled with '~' to represent water
 */
void initBoard(char board[][boardSize]) {
    for (int r = 0; r < boardSize; r++)
        for (int c = 0; c < boardSize; c++)
            board[r][c] = '~';
}

/*
 Precondition: board is a 2D array with the size of boardSize by boardSize.
 Postcondition: Displays board to the console
 when showShips is true it displays ships
 when showShips is false shows water
 */
void displayBoard(char board[][boardSize], bool showShips) {
    cout << "    ";
    for (int col = 1; col <= boardSize; col++) cout << setw(2) << col << " ";
    cout << endl;

    for (int row = 0; row < boardSize; row++) {
        cout << setw(2) << (row + 1) << "  ";
        for (int col = 0; col < boardSize; col++) {
            char c = board[row][col];
            if (!showShips && c == '#') c = '~'; // Hide ships if not showing
            cout << setw(2) << c << " ";
        }
        cout << endl;
    }
}

/*
 Precondition: x and y are coordinates within the board
 Postcondition: returns true if ship can be placed at (x, y) with direction (dir)
 */
bool canPlaceShip(char board[][boardSize], int x, int y, char dir, int length) {
    int xi = x - 1;
    int yi = y - 1;
    if (dir != 'H' && dir != 'V') return false;

    for (int i = 0; i < length; ++i) {
        int nx = xi + (dir == 'H' ? i : 0);
        int ny = yi + (dir == 'V' ? i : 0);
        if (nx < 0 || nx >= boardSize || ny < 0 || ny >= boardSize) return false;
        if (board[ny][nx] == '#') return false; // Overlaps existing ship
    }
    return true;
}

/*
 Precondition: ship has been defined with length
 Postcondition: places ship on board at (x, y) with direction (dir)
 Returns true if placed successfully otherwise fasle
 */
bool placeShip(char board[][boardSize], Ship &ship, int x, int y, char dir) {
    if (!canPlaceShip(board, x, y, dir, ship.length)) return false;
    int xi = x - 1;
    int yi = y - 1;
    ship.coordCount = 0;
    for (int i = 0; i < ship.length; ++i) {
        int nx = xi + (dir == 'H' ? i : 0);
        int ny = yi + (dir == 'V' ? i : 0);
        board[ny][nx] = '#';
        ship.coordsX[ship.coordCount] = nx;
        ship.coordsY[ship.coordCount] = ny;
        ship.coordCount++;
    }
    ship.hits = 0;
    return true;
}

/*
 Precondition: the array ships is big enough to hold numShips and those ships already exist in the array.
 Postcondition: places all computer ships randomly on the board
 */
void placeComputerShips(char board[][boardSize], Ship ships[]) {
    for (int shipIndex = 0; shipIndex < numShips; ++shipIndex) {
        bool placed = false;
        while (!placed) {
            int x = rand() % boardSize + 1;
            int y = rand() % boardSize + 1;
            char dir;
            if (rand() % 2 == 0) {
                dir = 'H';
            } else {
                dir = 'V';
            }
            placed = placeShip(board, ships[shipIndex], x, y, dir);
        }
    }
}

/*
 Precondition: the array ships is big enough to hold numShips and those ships already exist in the array.
 Postcondition: player is asked to place ships on board
 */
void userPlaceShips(char board[][boardSize], Ship ships[]) {
    for (int shipIndex = 0; shipIndex < numShips; ++shipIndex) {
        bool placed = false;
        cout << "\nPlacing ship: " << ships[shipIndex].name << " (length " << ships[shipIndex].length << ")\n";

        while (!placed) {
            int startX = getValidNumber("Enter starting X (1-" + to_string(boardSize) + "): ", 1, boardSize);
            int startY = getValidNumber("Enter starting Y (1-" + to_string(boardSize) + "): ", 1, boardSize);

            char dir = 'H';
            bool validDir = false;
            while (!validDir) {
                cout << "Direction (H or V): ";
                cin >> dir;
                if (dir == 'h' || dir == 'H') { dir = 'H'; validDir = true; }
                else if (dir == 'v' || dir == 'V') { dir = 'V'; validDir = true; }
                else { cout << "Invalid direction! Please enter H or V.\n"; }
            }

            if (placeShip(board, ships[shipIndex], startX, startY, dir)) {
                displayBoard(board, true);
                placed = true;
            } else {
                cout << "Invalid placement. Try again.\n";
            }
        }
    }
}

/*
 Precondition: the array ships is big enough to hold numShips and those ships already exist in the array.
 Postcondition: returns true if the shot hits a ship, updates board, and ship hits
 sunkShipName will contain the name of the ship that is sunk
 */
bool fireAtShip(char board[][boardSize], Ship ships[], int numShips, int x, int y, string &sunkShipName) {
    sunkShipName = "";
    if (board[y][x] == 'H' || board[y][x] == 'M') return false;

    for (int shipIndex = 0; shipIndex < numShips; ++shipIndex) {
        for (int coordIndex = 0; coordIndex < ships[shipIndex].coordCount; ++coordIndex) {
            if (ships[shipIndex].coordsX[coordIndex] == x && ships[shipIndex].coordsY[coordIndex] == y) {
                ships[shipIndex].hits++;
                board[y][x] = 'H';
                if (ships[shipIndex].hits >= ships[shipIndex].length) sunkShipName = ships[shipIndex].name;
                return true;
            }
        }
    }

    board[y][x] = 'M';
    return false;
}

/*
 Precondition: guessBoard is initialized
 Postcondition: returns true if shot at (x, y) is valid
 */
bool validShot(char guessBoard[][boardSize], int x, int y) {
    int xi = x - 1;
    int yi = y - 1;
    if (xi < 0 || xi >= boardSize || yi < 0 || yi >= boardSize) return false;
    char c = guessBoard[yi][xi];
    return !(c == 'H' || c == 'M');
}

/*
 Precondition: the array ships is big enough to hold numShips and those ships already exist in the array.
 Postcondition: returns true if all ships have been sunk
 */
bool allShipsSunk(Ship ships[], int numShips) {
    for (int shipIndex = 0; shipIndex < numShips; ++shipIndex) {
        if (ships[shipIndex].hits < ships[shipIndex].length) return false;
    }
    return true;
}

/*
 Precondition: min less than or equal to  max
 Postcondition: prompts user until valid integer in [min, max] is entered
 */
int getValidNumber(string prompt, int min, int max) {
    string input;
    int num;
    while (true) {
        cout << prompt;
        cin >> input;
        bool valid = true;
        num = 0;
        for (int i = 0; input[i] != '\0'; i++) {
            if (input[i] < '0' || input[i] > '9') {
                valid = false;
                break;
            }
            num = num * 10 + (input[i] - '0');
        }
        if (valid && num >= min && num <= max) break;
        cout << "Invalid input! Enter a number between " << min << " and " << max << ".\n";
    }
    return num;
}

