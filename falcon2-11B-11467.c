//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int score = 0;
    int ball_x = 100;
    int ball_y = 100;
    int paddle_x = 100;
    int paddle_y = 100;
    int paddle_speed = 5;
    int ball_speed = 5;

    while (1) {
        // Update ball position
        if (ball_x > 600 || ball_x < 0) {
            ball_x = 100;
            ball_y = 100;
            score += 1;
        }
        if (ball_y > 600 || ball_y < 0) {
            ball_y = 100;
            ball_x = 100;
            score += 1;
        }

        // Update paddle position
        if (paddle_x > 600 || paddle_x < 0) {
            paddle_x = 100;
            paddle_y = 100;
        }

        // Move ball
        ball_x += ball_speed;
        ball_y += ball_speed;

        // Move paddle
        paddle_x += paddle_speed;

        // Draw paddle
        printf("Paddle at (%d, %d)\n", paddle_x, paddle_y);

        // Draw ball
        printf("Ball at (%d, %d)\n", ball_x, ball_y);

        // Draw score
        printf("Score: %d\n", score);
    }

    return 0;
}