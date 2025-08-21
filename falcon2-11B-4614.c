//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Variables to hold the paddle and ball positions
    int paddle_x = 50;
    int paddle_y = 10;
    int ball_x = 25;
    int ball_y = 25;

    // Variables to hold the ball's speed and direction
    int ball_speed_x = 2;
    int ball_speed_y = 2;
    int ball_direction_x = 1;
    int ball_direction_y = 1;

    // Initialize the window
    system("clear");
    printf("Welcome to Peaceful Breakout!\n");

    // Main game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the game elements
        printf("X"); // Paddle
        printf("O"); // Ball
        printf("X");
        printf("X");
        printf("O");
        printf("X");
        printf("X");
        printf("O");

        // Check if the ball hits the paddle
        if (ball_x == paddle_x && abs(ball_y - paddle_y) <= 2) {
            ball_speed_x = -ball_speed_x;
            ball_direction_x = -ball_direction_x;
        }

        // Check if the ball hits the bottom wall
        if (ball_y + ball_speed_y >= 100) {
            ball_speed_y = -ball_speed_y;
            ball_direction_y = -ball_direction_y;
        }

        // Check if the ball hits the top wall
        if (ball_y <= 0) {
            ball_speed_y = -ball_speed_y;
            ball_direction_y = -ball_direction_y;
        }

        // Update the ball's position
        ball_x += ball_speed_x;
        ball_y += ball_speed_y;

        // Check if the ball hits the left wall
        if (ball_x <= 0) {
            ball_speed_x = -ball_speed_x;
            ball_direction_x = -ball_direction_x;
        }

        // Check if the ball hits the right wall
        if (ball_x >= 100) {
            ball_speed_x = -ball_speed_x;
            ball_direction_x = -ball_direction_x;
        }

        // Pause for a moment
        sleep(1);
    }

    return 0;
}