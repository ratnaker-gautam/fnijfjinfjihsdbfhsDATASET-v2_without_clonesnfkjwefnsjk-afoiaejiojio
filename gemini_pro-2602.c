//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the game state
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = 1;
    int ball_dy = -1;
    int paddle_x = WIDTH / 2;

    // Initialize the screen
    char screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Game loop
    while (1) {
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
        if (ball_y >= HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + 10) {
            ball_dy = -ball_dy;
        }

        // Check for game over
        if (ball_y >= HEIGHT) {
            printf("Game over!\n");
            break;
        }

        // Draw the screen
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == ball_y && j == ball_x) {
                    screen[i][j] = 'O';
                } else if (i == HEIGHT - 1 && j >= paddle_x && j < paddle_x + 10) {
                    screen[i][j] = '=';
                } else {
                    screen[i][j] = ' ';
                }
            }
        }

        // Print the screen
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", screen[i][j]);
            }
            printf("\n");
        }

        // Get input from the player
        char input = getchar();
        if (input == 'a') {
            paddle_x--;
        } else if (input == 'd') {
            paddle_x++;
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}