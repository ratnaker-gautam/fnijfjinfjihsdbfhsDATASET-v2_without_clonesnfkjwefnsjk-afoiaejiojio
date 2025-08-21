//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[WIDTH][HEIGHT];

int playerX, playerY;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the map
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Generate a random character for the map
            map[i][j] = rand() % 26 + 'a';
        }
    }

    // Place the player in the center of the map
    playerX = WIDTH / 2;
    playerY = HEIGHT / 2;

    // Main game loop
    while (1) {
        // Print the map
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        // Get the player's input
        char input = getchar();

        // Move the player based on the input
        switch (input) {
            case 'w':
                playerY--;
                break;
            case 'a':
                playerX--;
                break;
            case 's':
                playerY++;
                break;
            case 'd':
                playerX++;
                break;
        }

        // Check if the player has entered a new room
        if (map[playerX][playerY] == '+') {
            // Generate a new room
            for (int i = playerX - 3; i < playerX + 3; i++) {
                for (int j = playerY - 3; j < playerY + 3; j++) {
                    map[i][j] = rand() % 26 + 'a';
                }
            }
        }

        // Check if the player has won
        if (map[playerX][playerY] == 'z') {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}