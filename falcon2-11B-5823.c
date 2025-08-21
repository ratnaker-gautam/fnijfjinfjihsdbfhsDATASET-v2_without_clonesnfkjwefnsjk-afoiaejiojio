//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    // Initialization
    int paddle_width = 8;
    int paddle_height = 40;
    int ball_radius = 6;
    int ball_x_speed = 4;
    int ball_y_speed = 2;
    int paddle_x = 80;
    int paddle_y = 40;
    int ball_x = 20;
    int ball_y = 20;
    int score = 0;
    int lives = 3;
    int game_over = 0;
    int game_running = 1;

    // Game loop
    while (game_running) {
        // Ball movement
        ball_x += ball_x_speed;
        ball_y += ball_y_speed;

        // Paddle movement
        if (ball_y >= 0 && ball_y <= 20) {
            ball_y = 20;
        } else if (ball_y >= 40 && ball_y <= 60) {
            ball_y = 60;
        } else if (ball_y >= 80 && ball_y <= 100) {
            ball_y = 100;
        } else {
            game_over = 1;
        }

        // Paddle movement
        if (ball_x >= 0 && ball_x <= 19) {
            ball_x = 19;
        } else if (ball_x >= 21 && ball_x <= 39) {
            ball_x = 39;
        } else if (ball_x >= 41 && ball_x <= 59) {
            ball_x = 59;
        } else {
            game_over = 1;
        }

        // Ball collision with paddle
        if (abs(ball_x - paddle_x) <= ball_radius && abs(ball_y - paddle_y) <= ball_radius) {
            ball_x_speed = -ball_x_speed;
            ball_y_speed = -ball_y_speed;
        }

        // Ball collision with bottom wall
        if (ball_y >= 100) {
            ball_y = 100;
            ball_y_speed = -ball_y_speed;
        }

        // Ball collision with top wall
        if (ball_y <= 0) {
            ball_y = 0;
            ball_y_speed = -ball_y_speed;
        }

        // Ball collision with left wall
        if (ball_x <= 0) {
            ball_x = 0;
            ball_x_speed = -ball_x_speed;
        }

        // Ball collision with right wall
        if (ball_x >= 80) {
            ball_x = 80;
            ball_x_speed = -ball_x_speed;
        }

        // Score
        if (ball_y <= 0) {
            score++;
        }

        // Lives
        if (score % 5 == 0) {
            lives--;
        }

        // Game over
        if (lives == 0) {
            game_over = 1;
        }

        // Game running
        if (game_over == 0 && lives > 0) {
            printf("Score: %d\n", score);
            printf("Lives: %d\n", lives);
            printf("Game running...\n");
        } else {
            printf("Game over! Score: %d\n", score);
            game_running = 0;
        }
    }

    return 0;
}