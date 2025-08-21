//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    srand(time(NULL));

    // Create the table
    char table[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            table[y][x] = ' ';
        }
    }

    // Place the player
    int playerX = WIDTH / 2;
    int playerY = HEIGHT / 2;
    table[playerY][playerX] = '@';

    // Place the goal
    int goalX = rand() % WIDTH;
    int goalY = rand() % HEIGHT;
    table[goalY][goalX] = 'X';

    // Place the obstacles
    int numObstacles = rand() % 10;
    for (int i = 0; i < numObstacles; i++) {
        int obstacleX = rand() % WIDTH;
        int obstacleY = rand() % HEIGHT;
        if (obstacleX == playerX && obstacleY == playerY) {
            i--;
            continue;
        }
        table[obstacleY][obstacleX] = '#';
    }

    // Main game loop
    while (1) {
        // Display the table
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", table[y][x]);
            }
            printf("\n");
        }

        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                if (playerY > 0 && table[playerY - 1][playerX] != '#') {
                    table[playerY][playerX] = ' ';
                    playerY--;
                    table[playerY][playerX] = '@';
                }
                break;
            case 'a':
                if (playerX > 0 && table[playerY][playerX - 1] != '#') {
                    table[playerY][playerX] = ' ';
                    playerX--;
                    table[playerY][playerX] = '@';
                }
                break;
            case 's':
                if (playerY < HEIGHT - 1 && table[playerY + 1][playerX] != '#') {
                    table[playerY][playerX] = ' ';
                    playerY++;
                    table[playerY][playerX] = '@';
                }
                break;
            case 'd':
                if (playerX < WIDTH - 1 && table[playerY][playerX + 1] != '#') {
                    table[playerY][playerX] = ' ';
                    playerX++;
                    table[playerY][playerX] = '@';
                }
                break;
            case 'q':
                return 0;
        }

        // Check if the player has reached the goal
        if (playerX == goalX && playerY == goalY) {
            printf("You win!\n");
            return 0;
        }
    }

    return 0;
}