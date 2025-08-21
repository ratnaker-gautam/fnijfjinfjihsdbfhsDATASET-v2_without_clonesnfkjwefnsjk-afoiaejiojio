//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 5

#define BALL_X_SPEED 1
#define BALL_Y_SPEED 1

int main() {
    srand(time(NULL));

    // Initialize the game state
    int paddle_x1 = WIDTH / 2 - PADDLE_WIDTH / 2;
    int paddle_y1 = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int paddle_x2 = WIDTH / 2 - PADDLE_WIDTH / 2;
    int paddle_y2 = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_x_speed = BALL_X_SPEED;
    int ball_y_speed = BALL_Y_SPEED;

    // Main game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the game state
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == paddle_y1 && j >= paddle_x1 && j < paddle_x1 + PADDLE_WIDTH) {
                    printf("|");
                } else if (i == paddle_y2 && j >= paddle_x2 && j < paddle_x2 + PADDLE_WIDTH) {
                    printf("|");
                } else if (i == ball_y && j == ball_x) {
                    printf("O");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Update the game state
        ball_x += ball_x_speed;
        ball_y += ball_y_speed;
        paddle_y1 = ball_y / 2;
        paddle_y2 = ball_y / 2;

        // Handle collisions
        if (ball_x <= 0 || ball_x >= WIDTH - 1) {
            ball_x_speed = -ball_x_speed;
        }
        if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
            ball_y_speed = -ball_y_speed;
        }
        if (ball_x == paddle_x1 && ball_y >= paddle_y1 && ball_y < paddle_y1 + PADDLE_HEIGHT) {
            ball_x_speed = -ball_x_speed;
        }
        if (ball_x == paddle_x2 && ball_y >= paddle_y2 && ball_y < paddle_y2 + PADDLE_HEIGHT) {
            ball_x_speed = -ball_x_speed;
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}