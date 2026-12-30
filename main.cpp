#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ROWS = 10;
const int COLS = 10;

int main() {
    srand(time(0));

    int playerX = 0, playerY = 0;
    int startX = 0, startY = 0;
    int goalX = 9, goalY = 9;

    int lives = 3;
    int moves = 0;

    // Place 5 obstacles randomly
    int obsX[5], obsY[5];
    int placed = 0;

    while (placed < 5) {
        int x = rand() % COLS;
        int y = rand() % ROWS;

        // Not on player start
        if (x == startX && y == startY) continue;

        // Not on goal
        if (x == goalX && y == goalY) continue;

        // Not on another obstacle
        bool duplicate = false;
        for (int i = 0; i < placed; i++) {
            if (obsX[i] == x && obsY[i] == y) {
                duplicate = true;
            }
        }
        if (duplicate) continue;

        obsX[placed] = x;
        obsY[placed] = y;
        placed++;
    }

    char input;
    string message = "";

    while (true) {
        // Draw grid
        for (int y = 0; y < ROWS; y++) {
            for (int x = 0; x < COLS; x++) {
                if (x == playerX && y == playerY) {
                    cout << "@ ";
                } else if (x == goalX && y == goalY) {
                    cout << "G ";
                } else {
                    bool isObstacle = false;
                    for (int i = 0; i < 5; i++) {
                        if (obsX[i] == x && obsY[i] == y) {
                            isObstacle = true;
                        }
                    }
                    if (isObstacle) cout << "# ";
                    else cout << ". ";
                }
            }
            cout << endl;
        }

        cout << "\nLives: " << lives << " | Moves: " << moves << endl;
        if (message != "") cout << message << endl;
        message = "";

        cout << "Move (w/a/s/d, q to quit): ";
        cin >> input;

        if (input == 'q' || input == 'Q') {
            cout << "Game exited." << endl;
            break;
        }

        int newX = playerX;
        int newY = playerY;

        if (input == 'w' || input == 'W') newY--;
        else if (input == 's' || input == 'S') newY++;
        else if (input == 'a' || input == 'A') newX--;
        else if (input == 'd' || input == 'D') newX++;
        else {
            message = "Invalid move! Use w/a/s/d";
            continue;
        }

        // Boundary check
        if (newX < 0 || newX >= COLS || newY < 0 || newY >= ROWS) {
            message = "You cannot go outside the grid!";
            continue;
        }

        moves++;

        // Obstacle collision check
        bool hitObstacle = false;
        for (int i = 0; i < 5; i++) {
            if (obsX[i] == newX && obsY[i] == newY) {
                hitObstacle = true;
            }
        }

        if (hitObstacle) {
            lives--;
            if (lives <= 0) {
                cout << "\nGame Over! You lost all lives." << endl;
                cout << "Total Moves: " << moves << endl;
                break;
            } else {
                playerX = startX;
                playerY = startY;
                message = "You hit an obstacle! -1 Life. Back to start.";
                continue;
            }
        }

        playerX = newX;
        playerY = newY;

        // Win check
        if (playerX == goalX && playerY == goalY) {
            cout << "\nYou Win! You reached the goal!" << endl;
            cout << "Total Moves: " << moves << endl;
            cout << "Lives Left: " << lives << endl;
            break;
        }
    }

    return 0;
}
