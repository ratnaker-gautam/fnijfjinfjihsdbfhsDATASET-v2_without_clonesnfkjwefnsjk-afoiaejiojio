//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

    // Create the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    // Create the ball
    grid[bally][ballx] = 1;

    // Game loop
    while (1) {
        // Clear the screen
        printf("\033[2J\033[H");

        // Print the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1) {
                    printf("■");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Update the ball's position
        ballx += dx;
        bally += dy;

        // Check if the ball has hit a wall
        if (ballx == 0 || ballx == WIDTH - 1) {
            dx *= -1;
        }
        if (bally == 0) {
            dy *= -1;
        }

        // Check if the ball has hit the paddle
        if (bally == HEIGHT - 1) {
            if (ballx >= WIDTH / 2 - 3 && ballx <= WIDTH / 2 + 3) {
                dy *= -1;
            }
        }

        // Check if the ball has hit a brick
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 2 && ballx == j && bally == i) {
                    dx *= -1;
                    dy *= -1;
                    grid[i][j] = 0;
                    score++;
                }
            }
        }

        // Check if the player has lost
        if (bally == HEIGHT) {
            printf("Game over!\n");
            break;
        }

        // Check if the player has won
        int bricks = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 2) {
                    bricks++;
                }
            }
        }
        if (bricks == 0) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}