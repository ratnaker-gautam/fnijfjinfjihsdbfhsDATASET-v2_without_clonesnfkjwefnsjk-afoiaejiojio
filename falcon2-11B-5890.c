//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 80
#define PADDLE_SPEED 2
#define BALL_RADIUS 10
#define BALL_SPEED 2
#define SCORE_WIDTH 50
#define SCORE_HEIGHT 20
#define SCORE_X 10
#define SCORE_Y 20
#define PADDLE_X 10
#define PADDLE_Y 10

int main() {
    srand(time(0));

    int paddle1_x = 0;
    int paddle1_y = 0;
    int paddle2_x = 0;
    int paddle2_y = 0;
    int ball_x = 0;
    int ball_y = 0;
    int score1 = 0;
    int score2 = 0;

    while (1) {
        // Clear the screen
        printf("\033[2J");

        // Fill the background with black
        printf("\033[H\033[J");
        printf("\033[1;1H");
        printf("\033[30;1H");

        // Move the paddles
        if (paddle1_y > SCREEN_HEIGHT - PADDLE_HEIGHT) {
            paddle1_y = SCREEN_HEIGHT - PADDLE_HEIGHT;
        }
        if (paddle1_y < 0) {
            paddle1_y = 0;
        }
        if (paddle2_y > SCREEN_HEIGHT - PADDLE_HEIGHT) {
            paddle2_y = SCREEN_HEIGHT - PADDLE_HEIGHT;
        }
        if (paddle2_y < 0) {
            paddle2_y = 0;
        }
        paddle1_x += PADDLE_SPEED;
        if (paddle1_x > SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle1_x = SCREEN_WIDTH - PADDLE_WIDTH;
        }
        paddle2_x += PADDLE_SPEED;
        if (paddle2_x > SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle2_x = SCREEN_WIDTH - PADDLE_WIDTH;
        }

        // Move the ball
        ball_x += BALL_SPEED;
        ball_y += BALL_SPEED;

        if (ball_x > SCREEN_WIDTH - BALL_RADIUS) {
            ball_x = SCREEN_WIDTH - BALL_RADIUS;
        }
        if (ball_x < 0) {
            ball_x = 0;
        }
        if (ball_y > SCREEN_HEIGHT - BALL_RADIUS) {
            ball_y = SCREEN_HEIGHT - BALL_RADIUS;
        }
        if (ball_y < 0) {
            ball_y = 0;
        }

        // Check for collisions
        if (paddle1_x + PADDLE_WIDTH > ball_x && ball_x < paddle1_x) {
            if (paddle1_y + PADDLE_HEIGHT > ball_y && ball_y < paddle1_y) {
                ball_x = SCREEN_WIDTH - BALL_RADIUS;
                ball_y = SCREEN_HEIGHT - BALL_RADIUS;
                ball_x += BALL_SPEED;
                ball_y += BALL_SPEED;
            }
        }
        if (paddle2_x + PADDLE_WIDTH > ball_x && ball_x < paddle2_x) {
            if (paddle2_y + PADDLE_HEIGHT > ball_y && ball_y < paddle2_y) {
                ball_x = SCREEN_WIDTH - BALL_RADIUS;
                ball_y = SCREEN_HEIGHT - BALL_RADIUS;
                ball_x += BALL_SPEED;
                ball_y += BALL_SPEED;
            }
        }

        // Update the scores
        if (ball_x >= SCORE_X && ball_x <= SCORE_X + SCORE_WIDTH && ball_y >= SCORE_Y && ball_y <= SCORE_Y + SCORE_HEIGHT) {
            if (score1 == 0) {
                score1++;
            }
            else if (score2 == 0) {
                score2++;
            }
            ball_x = SCREEN_WIDTH - BALL_RADIUS;
            ball_y = SCREEN_HEIGHT - BALL_RADIUS;
            ball_x += BALL_SPEED;
            ball_y += BALL_SPEED;
        }

        // Update the paddle positions
        printf("Paddle 1: (%d, %d)\n", paddle1_x, paddle1_y);
        printf("Paddle 2: (%d, %d)\n", paddle2_x, paddle2_y);

        // Draw the paddles
        printf("\033[H\033[J");
        printf("\033[1;1H");
        printf("\033[31;1H");
        printf("\033[2J");
        printf(" ");
        printf("\033[H\033[J");
        printf("\033[1;1H");
        printf("\033[32;1H");
        printf("\033[2J");
        printf(" ");
        printf("\033[H\033[J");
        printf("\033[1;1H");
        printf("\033[33;1H");
        printf("\033[2J");

        // Draw the ball
        printf("\033[H\033[J");
        printf("\033[1;1H");
        printf("\033[34;1H");
        printf("\033[2J");
        printf("*");

        // Draw the scores
        printf("\033[H\033[J");
        printf("\033[1;1H");
        printf("\033[35;1H");
        printf("\033[2J");
        printf("Score 1: %d", score1);
        printf("Score 2: %d", score2);

        // Wait for 1 second before updating the screen again
        sleep(1);
    }

    return 0;
}