//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Initialize random seed
    int playerX = 0, playerY = 0; // Player coordinates
    int maze[100][100] = {0}; // Maze with walls
    int treasureX = rand() % 100, treasureY = rand() % 100; // Treasure coordinates
    int gameOver = 0; // Game over flag

    // Initialize maze with walls
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            maze[i][j] = 1;
        }
    }

    // Initialize game
    printf("Welcome to the Maze Game!\n");
    printf("The treasure is hidden somewhere in the maze.\n");
    printf("Use the arrow keys to navigate.\n");
    printf("Press 'q' to quit.\n");

    // Main game loop
    while (!gameOver) {
        // Clear screen
        system("clear");

        // Print maze
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                if (maze[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Print player
        printf("You are here: (%d, %d)\n", playerX, playerY);

        // Get player input
        char input = getchar();

        // Move player
        switch (input) {
            case 'w':
                if (playerY > 0 && maze[playerY - 1][playerX]!= 1) {
                    playerY--;
                }
                break;
            case's':
                if (playerY < 99 && maze[playerY + 1][playerX]!= 1) {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 0 && maze[playerY][playerX - 1]!= 1) {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < 99 && maze[playerY][playerX + 1]!= 1) {
                    playerX++;
                }
                break;
            case 'q':
                gameOver = 1;
                break;
            default:
                break;
        }

        // Check if player reached treasure
        if (playerX == treasureX && playerY == treasureY) {
            printf("Congratulations! You found the treasure!\n");
            gameOver = 1;
        }
    }

    return 0;
}