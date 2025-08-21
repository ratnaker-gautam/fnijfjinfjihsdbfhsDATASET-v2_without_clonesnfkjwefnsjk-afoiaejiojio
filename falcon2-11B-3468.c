//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: light-weight
#include <stdio.h>
#include <math.h>

#define PI 3.14159265

int main(void)
{
    int score1 = 0, score2 = 0;
    int paddle1_y = 100, paddle2_y = 100;
    int paddle1_x = 50, paddle2_x = 50;
    int ball_x = 50;
    int ball_y = 50;
    int speed = 2;

    int is_game_on = 1;

    while (is_game_on) {
        // Draw the ball
        printf("Ball at %d %d\n", ball_x, ball_y);

        // Update ball's position
        if (ball_y > 150) {
            ball_y = 150;
            ball_x = (rand() % 2 == 0? paddle1_x : paddle2_x);
        }
        else if (ball_y < 0) {
            ball_y = 0;
            ball_x = (rand() % 2 == 0? paddle1_x : paddle2_x);
        }
        else {
            ball_x += speed;
        }

        // Update paddle1 position
        if (paddle1_y > ball_y - 10 && paddle1_y < ball_y + 10) {
            paddle1_y += (ball_y - paddle1_y) / 2;
        }

        // Update paddle2 position
        if (paddle2_y > ball_y - 10 && paddle2_y < ball_y + 10) {
            paddle2_y += (ball_y - paddle2_y) / 2;
        }

        // Check for collisions
        if (paddle1_x > ball_x && ball_x < paddle1_x + 10) {
            ball_x = (rand() % 2 == 0? paddle1_x : paddle2_x);
        }
        else if (paddle2_x > ball_x && ball_x < paddle2_x + 10) {
            ball_x = (rand() % 2 == 0? paddle1_x : paddle2_x);
        }

        // Increment scores
        if (ball_y > paddle1_y && ball_y < paddle1_y + 10) {
            score1++;
        }
        else if (ball_y < paddle2_y && ball_y > paddle2_y - 10) {
            score2++;
        }

        // Draw paddles and scores
        printf("Paddle1 at %d %d\n", paddle1_x, paddle1_y);
        printf("Paddle2 at %d %d\n", paddle2_x, paddle2_y);
        printf("Score1: %d, Score2: %d\n", score1, score2);

        // Restart ball if it hits the top or bottom
        if (ball_y > 150 || ball_y < 0) {
            ball_y = 50;
            ball_x = (rand() % 2 == 0? paddle1_x : paddle2_x);
            is_game_on = 0;
        }
    }

    return 0;
}