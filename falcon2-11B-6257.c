//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int width = 500;
    int height = 400;
    int ball_radius = 10;
    int paddle_height = 50;
    int paddle_width = 10;
    int score = 0;
    int lives = 3;
    int gravity = 0.5;

    int ball_x = (width - ball_radius) / 2;
    int ball_y = (height - ball_radius) / 2;
    int paddle_x = (width - paddle_width) / 2;
    int paddle_y = (height - paddle_height) / 2;

    srand(time(NULL));

    while (1) {
        // Update ball position
        ball_x += (rand() % (width - ball_radius * 2)) - (width - ball_radius * 2);
        ball_y += (rand() % (height - ball_radius * 2)) - (height - ball_radius * 2);

        // Check for collisions
        if (ball_x < 0 || ball_x > width - ball_radius ||
            ball_y < 0 || ball_y > height - ball_radius) {
            ball_x = (width - ball_radius) / 2;
            ball_y = (height - ball_radius) / 2;
        }

        if (ball_x < paddle_x + paddle_width &&
            ball_x > paddle_x &&
            ball_y > paddle_y &&
            ball_y < paddle_y + paddle_height) {
            ball_x = (width - ball_radius) / 2;
            ball_y = (height - ball_radius) / 2;
        }

        if (ball_y < 0 || ball_y > height - ball_radius) {
            ball_x = (width - ball_radius) / 2;
            ball_y = (height - ball_radius) / 2;
        }

        // Update paddle position
        if (paddle_y > height - paddle_height) {
            paddle_y = height - paddle_height;
        } else if (paddle_y < 0) {
            paddle_y = 0;
        } else if (paddle_y > height - paddle_height &&
                paddle_x < (width - paddle_width) / 2) {
            paddle_y += gravity;
        }

        // Check for game over
        if (lives <= 0) {
            printf("Game over!\n");
            break;
        }

        // Update score
        if (ball_y > height - ball_radius) {
            score++;
            ball_y = (height - ball_radius) / 2;
            lives--;
        }

        // Draw graphics
        printf("Score: %d\n", score);
        printf("Lives: %d\n", lives);
        printf("Ball X: %d\n", ball_x);
        printf("Ball Y: %d\n", ball_y);
        printf("Paddle X: %d\n", paddle_x);
        printf("Paddle Y: %d\n\n", paddle_y);
    }

    return 0;
}