//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

int main() {
    srand(time(NULL));
    int playerX = 0, playerY = 0, playerDir = 1; // Initialize player position and direction
    int map[10][10] = {0}; // Initialize map with all walls
    map[0][0] = 1; // Set starting position as open
    map[9][9] = 2; // Set exit position as open

    while (true) {
        system("cls"); // Clear screen

        // Print map
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (map[i][j] == 1) {
                    printf("#");
                } else if (map[i][j] == 2) {
                    printf("E");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Check for collision with walls
        if (map[playerX][playerY] == 1) {
            printf("You hit a wall!\n");
            exit(0);
        }

        // Move player based on direction
        if (playerDir == 1) {
            playerY++;
        } else if (playerDir == 2) {
            playerX++;
        } else if (playerDir == 3) {
            playerY--;
        } else if (playerDir == 4) {
            playerX--;
        }

        // Check for collision with exit
        if (map[playerX][playerY] == 2) {
            printf("You escaped the haunted house!\n");
            exit(0);
        }
    }

    return 0;
}