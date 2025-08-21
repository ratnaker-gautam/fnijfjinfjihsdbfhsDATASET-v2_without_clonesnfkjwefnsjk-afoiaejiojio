//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize game variables
    int playerX = 0;
    int playerY = 0;
    int enemyX = 0;
    int enemyY = 0;
    int score = 0;
    int gameOver = 0;

    // Set game parameters
    int level = 1;
    int width = 20;
    int height = 10;

    // Create game grid
    char grid[level][width + 2];
    for (int i = 0; i < level; i++) {
        for (int j = 0; j < width + 2; j++) {
            grid[i][j] = '-';
        }
    }

    // Generate starting positions for player and enemy
    srand(time(NULL));
    playerX = rand() % (width + 1);
    playerY = rand() % (height + 1);
    enemyX = rand() % (width + 1);
    enemyY = rand() % (height + 1);

    // Print game grid
    printf("\n%s\n", "    A   B   C   D   E   F   G   H   I");
    for (int i = 0; i < level; i++) {
        for (int j = 0; j < width + 2; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    // Game loop
    while (!gameOver) {
        // Check for collisions
        if (playerX == enemyX && playerY == enemyY) {
            gameOver = 1;
            printf("\nGame over!\n");
        }

        // Move player and enemy
        if (playerX == width + 1) {
            playerX = 0;
        } else if (playerX == 0) {
            playerX = width + 1;
        }
        if (playerY == height + 1) {
            playerY = 0;
        } else if (playerY == 0) {
            playerY = height + 1;
        }
        if (enemyX == width + 1) {
            enemyX = 0;
        } else if (enemyX == 0) {
            enemyX = width + 1;
        }
        if (enemyY == height + 1) {
            enemyY = 0;
        } else if (enemyY == 0) {
            enemyY = height + 1;
        }

        // Update score
        if (playerX == enemyX && playerY == enemyY) {
            score++;
            printf("\nYou scored!\n");
        }

        // Print updated game grid
        printf("\n%s\n", "    A   B   C   D   E   F   G   H   I");
        for (int i = 0; i < level; i++) {
            for (int j = 0; j < width + 2; j++) {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }

        // Delay for visual effect
        sleep(1);
    }

    // Print final score
    printf("\nFinal score: %d\n", score);

    return 0;
}