//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define BALL_RADIUS 10
#define PADDLE_WIDTH 50
#define PADDLE_HEIGHT 100

int main() {
    srand(time(NULL));

    int paddle_x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    int paddle_y = HEIGHT - PADDLE_HEIGHT;
    int ball_x = (WIDTH / 2) - BALL_RADIUS;
    int ball_y = HEIGHT / 2 - BALL_RADIUS;

    while (1) {
        // Clear the screen
        system("clear");

        // Set the background color
        printf("\033[1;30;42m");

        // Draw the paddles
        printf("Paddle1: (%d, %d)\n", paddle_x, paddle_y);
        printf("Paddle2: (%d, %d)\n", paddle_x + PADDLE_WIDTH, paddle_y);

        // Move the paddles up and down
        if (paddle_y > 0) {
            paddle_y -= 10;
        }
        if (paddle_y < HEIGHT - PADDLE_HEIGHT) {
            paddle_y += 10;
        }

        // Move the ball left and right
        if (ball_x > 0) {
            ball_x -= 5;
        }
        if (ball_x < WIDTH - BALL_RADIUS) {
            ball_x += 5;
        }

        // Move the ball up and down
        if (ball_y > 0) {
            ball_y -= 5;
        }
        if (ball_y < HEIGHT - BALL_RADIUS) {
            ball_y += 5;
        }

        // Check if the ball hits the paddles
        if (ball_x > paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
            if (ball_y > paddle_y && ball_y < paddle_y + PADDLE_HEIGHT) {
                ball_x = (WIDTH / 2) - BALL_RADIUS;
                ball_y = HEIGHT / 2 - BALL_RADIUS;
            }
        }

        // Check if the ball hits the top or bottom of the screen
        if (ball_y > HEIGHT - BALL_RADIUS) {
            ball_x = (WIDTH / 2) - BALL_RADIUS;
            ball_y = HEIGHT / 2 - BALL_RADIUS;
        }
        if (ball_y < 0) {
            ball_x = (WIDTH / 2) - BALL_RADIUS;
            ball_y = HEIGHT / 2 - BALL_RADIUS;
        }

        // Draw the ball
        printf("Ball: (%d, %d)\n", ball_x, ball_y);

        // Check if the ball hits the left or right side of the screen
        if (ball_x < 0) {
            ball_x = (WIDTH / 2) - BALL_RADIUS;
            ball_y = HEIGHT / 2 - BALL_RADIUS;
        }
        if (ball_x > WIDTH - BALL_RADIUS) {
            ball_x = (WIDTH / 2) - BALL_RADIUS;
            ball_y = HEIGHT / 2 - BALL_RADIUS;
        }

        // Check if the game is over
        if (ball_x > WIDTH - BALL_RADIUS && ball_y > HEIGHT - BALL_RADIUS) {
            printf("Game Over!\n");
            break;
        }

        // Wait for 10 milliseconds before the next frame
        usleep(10000);
    }

    return 0;
}