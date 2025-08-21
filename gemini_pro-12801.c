//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Create the player
    int playerX = WIDTH / 2;
    int playerY = HEIGHT - 1;

    // Create the enemies
    int numEnemies = 10;
    int enemiesX[numEnemies];
    int enemiesY[numEnemies];
    for (int i = 0; i < numEnemies; i++) {
        enemiesX[i] = rand() % WIDTH;
        enemiesY[i] = rand() % HEIGHT;
    }

    // Game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Draw the player
        board[playerY][playerX] = '@';

        // Draw the enemies
        for (int i = 0; i < numEnemies; i++) {
            board[enemiesY[i]][enemiesX[i]] = 'E';
        }

        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                if (playerY > 0) {
                    playerY--;
                }
                break;
            case 's':
                if (playerY < HEIGHT - 1) {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 0) {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < WIDTH - 1) {
                    playerX++;
                }
                break;
        }

        // Move the enemies
        for (int i = 0; i < numEnemies; i++) {
            int dx = playerX - enemiesX[i];
            int dy = playerY - enemiesY[i];

            if (abs(dx) > abs(dy)) {
                if (dx > 0) {
                    enemiesX[i]++;
                } else {
                    enemiesX[i]--;
                }
            } else {
                if (dy > 0) {
                    enemiesY[i]++;
                } else {
                    enemiesY[i]--;
                }
            }
        }

        // Check for collisions
        for (int i = 0; i < numEnemies; i++) {
            if (playerX == enemiesX[i] && playerY == enemiesY[i]) {
                printf("Game over!\n");
                return 0;
            }
        }
    }

    return 0;
}