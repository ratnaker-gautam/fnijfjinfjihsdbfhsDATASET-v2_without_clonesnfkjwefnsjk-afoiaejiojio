//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL '#'
#define PADDLE '|'
#define BLOCK 'O'

int main() {
    // Initialize the game state
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT - 2;
    int ball_dx = 1;
    int ball_dy = -1;

    int paddle_x = WIDTH / 2;
    int paddle_y = HEIGHT - 1;

    int blocks[HEIGHT - 2][WIDTH];
    for (int i = 0; i < HEIGHT - 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            blocks[i][j] = BLOCK;
        }
    }

    // Main game loop
    while (1) {
        // Clear the screen
        printf("\033[2J");

        // Draw the game state
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == ball_y && j == ball_x) {
                    printf("%c", BALL);
                } else if (i == paddle_y && j == paddle_x) {
                    printf("%c", PADDLE);
                } else if (blocks[i][j] == BLOCK) {
                    printf("%c", BLOCK);
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Update the ball's position
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check for collisions with the walls
        if (ball_x < 0 || ball_x >= WIDTH) {
            ball_dx = -ball_dx;
        }
        if (ball_y < 0) {
            ball_dy = -ball_dy;
        }

        // Check for collisions with the paddle
        if (ball_y == paddle_y && ball_x >= paddle_x && ball_x <= paddle_x + 1) {
            ball_dy = -ball_dy;
        }

        // Check for collisions with the blocks
        for (int i = 0; i < HEIGHT - 2; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (blocks[i][j] == BLOCK && ball_x == j && ball_y == i) {
                    blocks[i][j] = ' ';
                    ball_dy = -ball_dy;
                }
            }
        }

        // Check for win condition
        int num_blocks = 0;
        for (int i = 0; i < HEIGHT - 2; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (blocks[i][j] == BLOCK) {
                    num_blocks++;
                }
            }
        }
        if (num_blocks == 0) {
            printf("You win!\n");
            break;
        }

        // Check for lose condition
        if (ball_y >= HEIGHT) {
            printf("You lose!\n");
            break;
        }

        // Sleep for a short time
        usleep(10000);
    }

    return 0;
}