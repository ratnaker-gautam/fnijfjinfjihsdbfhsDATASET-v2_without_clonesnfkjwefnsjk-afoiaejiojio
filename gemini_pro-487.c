//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the game state
    int grid[HEIGHT][WIDTH];
    int ballx = WIDTH / 2;
    int bally = HEIGHT / 2;
    int dx = 1;
    int dy = 1;
    int score = 0;

    // Initialize the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    // Create the paddle
    for (int i = 0; i < 5; i++) {
        grid[HEIGHT - 1][WIDTH / 2 - 2 + i] = 1;
    }

    // Create the bricks
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i + 1][j + 4] = 1;
        }
    }

    // Main game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Move the ball
        ballx += dx;
        bally += dy;

        // Check for collisions with the walls
        if (ballx < 0 || ballx >= WIDTH) {
            dx = -dx;
        }
        if (bally < 0) {
            dy = -dy;
        }

        // Check for collisions with the paddle
        if (bally == HEIGHT - 1 && ballx >= WIDTH / 2 - 2 && ballx <= WIDTH / 2 + 2) {
            dy = -dy;
        }

        // Check for collisions with the bricks
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1 && ballx >= j && ballx <= j + 1 && bally >= i && bally <= i + 1) {
                    grid[i][j] = 0;
                    score++;
                    dy = -dy;
                }
            }
        }

        // Check for game over
        if (bally >= HEIGHT) {
            printf("Game over! Score: %d\n", score);
            break;
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}