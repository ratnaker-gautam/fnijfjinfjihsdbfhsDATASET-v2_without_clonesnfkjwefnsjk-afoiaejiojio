//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

char screen[HEIGHT][WIDTH];

int main() {
    int x, y, dx, dy, ballr;
    int bricks, score;

    // Initialize the screen
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Initialize the ball
    x = WIDTH / 2;
    y = HEIGHT - 2;
    dx = 1;
    dy = -1;
    ballr = 1;

    // Initialize the bricks
    bricks = 20;
    for (y = 0; y < 5; y++) {
        for (x = 0; x < 4; x++) {
            screen[y][x] = '#';
        }
    }

    // Initialize the score
    score = 0;

    // Main game loop
    while (1) {
        // Clear the screen
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                printf("%c", screen[y][x]);
            }
            printf("\n");
        }

        // Move the ball
        x += dx;
        y += dy;

        // Check if the ball has hit the left or right wall
        if (x < 0 || x >= WIDTH) {
            dx = -dx;
        }

        // Check if the ball has hit the top wall
        if (y < 0) {
            dy = -dy;
        }

        // Check if the ball has hit the bottom wall
        if (y >= HEIGHT) {
            break;
        }

        // Check if the ball has hit a brick
        for (y = 0; y < 5; y++) {
            for (x = 0; x < 4; x++) {
                if (screen[y][x] == '#') {
                    if (x < ballr + 1 && x > ballr - 1 && y < ballr + 1 && y > ballr - 1) {
                        dx = -dx;
                        dy = -dy;
                        screen[y][x] = ' ';
                        bricks--;
                        score++;
                    }
                }
            }
        }

        // Update the screen
        screen[y][x] = 'O';
    }

    // Game over
    printf("Game over! Score: %d\n", score);

    return 0;
}