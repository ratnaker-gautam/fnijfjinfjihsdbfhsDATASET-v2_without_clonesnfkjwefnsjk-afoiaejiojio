//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define BALL_RADIUS 10
#define PADDLE_WIDTH 50
#define PADDLE_HEIGHT 100
#define PADDLE_SPEED 5
#define BALL_SPEED 3

int main() {
    // Initialize the ball
    srand(time(NULL));
    int ball_x = rand() % WIDTH;
    int ball_y = rand() % HEIGHT;

    // Initialize the paddle
    int paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    int paddle_y = HEIGHT - PADDLE_HEIGHT;

    // Game loop
    while (1) {
        // Clear the screen
        printf("\e[H");

        // Draw the ball
        printf("\e[38;5;%dH", 255 - ball_x);
        printf("\e[38;5;%dH", 255 - ball_y);

        // Draw the paddle
        printf("\e[38;5;%dH", 255 - paddle_x);
        printf("\e[38;5;%dH", 255 - paddle_y);

        // Move the ball
        ball_x += BALL_SPEED;
        ball_y += BALL_SPEED;

        // Check for collision with the paddle
        if (ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH &&
            ball_y >= paddle_y && ball_y <= paddle_y + PADDLE_HEIGHT) {
            // Move the ball back if it hits the paddle
            ball_x = rand() % WIDTH;
            ball_y = rand() % HEIGHT;
        }

        // Check for collision with the bottom wall
        if (ball_y + BALL_RADIUS >= HEIGHT) {
            // Move the ball back if it hits the bottom wall
            ball_x = rand() % WIDTH;
            ball_y = rand() % HEIGHT;
        }

        // Check for collision with the left wall
        if (ball_x + BALL_RADIUS >= WIDTH) {
            // Move the ball back if it hits the left wall
            ball_x = rand() % WIDTH;
            ball_y = rand() % HEIGHT;
        }

        // Check for collision with the right wall
        if (ball_x - BALL_RADIUS <= 0) {
            // Move the ball back if it hits the right wall
            ball_x = rand() % WIDTH;
            ball_y = rand() % HEIGHT;
        }

        // Move the paddle up and down
        paddle_y -= PADDLE_SPEED;

        // Check for collision with the top wall
        if (paddle_y + PADDLE_HEIGHT < 0) {
            paddle_y = HEIGHT - PADDLE_HEIGHT;
        }

        // Check for collision with the bottom wall
        if (paddle_y < 0) {
            paddle_y = 0;
        }

        // Check for collision with the ball
        if (paddle_x + PADDLE_WIDTH >= ball_x && paddle_x <= ball_x + BALL_RADIUS &&
            paddle_y >= ball_y && paddle_y <= ball_y + BALL_RADIUS) {
            // Move the ball back if it hits the paddle
            ball_x = rand() % WIDTH;
            ball_y = rand() % HEIGHT;
        }

        // Move the ball
        ball_x += BALL_SPEED;
        ball_y += BALL_SPEED;

        // Check for collision with the ball
        if (ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH &&
            ball_y >= paddle_y && ball_y <= paddle_y + PADDLE_HEIGHT) {
            // Move the ball back if it hits the paddle
            ball_x = rand() % WIDTH;
            ball_y = rand() % HEIGHT;
        }

        // Draw the ball
        printf("\e[38;5;%dH", 255 - ball_x);
        printf("\e[38;5;%dH", 255 - ball_y);

        // Draw the paddle
        printf("\e[38;5;%dH", 255 - paddle_x);
        printf("\e[38;5;%dH", 255 - paddle_y);

        // Delay for the next frame
        sleep(1);
    }
    return 0;
}