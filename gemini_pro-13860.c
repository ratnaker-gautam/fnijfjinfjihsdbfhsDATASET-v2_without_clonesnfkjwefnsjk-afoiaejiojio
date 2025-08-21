//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the game
    char grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    // Create the player's ship
    int shipX = WIDTH / 2;
    int shipY = HEIGHT - 1;
    grid[shipY][shipX] = '^';

    // Create the invaders
    int numInvaders = 10;
    int invadersX[numInvaders];
    int invadersY[numInvaders];
    for (int i = 0; i < numInvaders; i++) {
        invadersX[i] = rand() % WIDTH;
        invadersY[i] = rand() % (HEIGHT - 2);
        grid[invadersY[i]][invadersX[i]] = 'o';
    }

    // Main game loop
    while (1) {
        // Handle input
        char input = getchar();
        if (input == 'a') {
            shipX--;
        } else if (input == 'd') {
            shipX++;
        } else if (input == ' ') {
            // Fire a bullet
            int bulletX = shipX;
            int bulletY = shipY - 1;
            while (bulletY >= 0 && grid[bulletY][bulletX] == ' ') {
                grid[bulletY][bulletX] = '|';
                bulletY--;
            }
        }

        // Update the invaders
        for (int i = 0; i < numInvaders; i++) {
            // Move the invader
            invadersX[i] += rand() % 3 - 1;
            invadersY[i] += rand() % 3 - 1;

            // Check if the invader has collided with the player's ship
            if (invadersX[i] == shipX && invadersY[i] == shipY) {
                printf("Game over!\n");
                return 0;
            }

            // Check if the invader has reached the bottom of the screen
            if (invadersY[i] == HEIGHT - 1) {
                printf("Game over!\n");
                return 0;
            }
        }

        // Clear the screen
        printf("\033[2J");

        // Draw the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}