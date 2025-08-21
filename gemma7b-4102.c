//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5
#define PADDLE_SPEED 5
#define BALL_SPEED 3

int main()
{
    int paddle_x1 = MAX_PADDLE_SIZE / 2;
    int paddle_y1 = 0;
    int paddle_x2 = MAX_PADDLE_SIZE / 2;
    int paddle_y2 = MAX_PADDLE_SIZE - 1;
    int ball_x = MAX_BALL_SIZE / 2;
    int ball_y = MAX_BALL_SIZE / 2;
    int ball_dx = BALL_SPEED;
    int ball_dy = BALL_SPEED;
    int score1 = 0;
    int score2 = 0;

    // Seed random number generator
    srand(time(NULL));

    // Game loop
    while (score1 < 11 && score2 < 11)
    {
        // Draw the paddle and ball
        printf("*******************************\n");
        printf("           /\n");
        printf("          ||\\/\n");
        printf("           \__) \n");
        printf("Paddle 1: (%d, %d)\n", paddle_x1, paddle_y1);
        printf("Paddle 2: (%d, %d)\n", paddle_x2, paddle_y2);
        printf("Ball: (%d, %d)\n", ball_x, ball_y);
        printf("Score: %d - %d\n", score1, score2);
        printf("*******************************\n");

        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check if the ball has hit a paddle
        if (ball_x + ball_dx >= paddle_x1 && ball_x + ball_dx <= paddle_x1 + MAX_PADDLE_SIZE && ball_y == paddle_y1)
        {
            ball_dx *= -1;
        }
        else if (ball_x - ball_dx >= paddle_x2 && ball_x - ball_dx <= paddle_x2 + MAX_PADDLE_SIZE && ball_y == paddle_y2)
        {
            ball_dx *= -1;
        }

        // Check if the ball has hit the wall
        if (ball_x >= MAX_BALL_SIZE || ball_x <= 0)
        {
            ball_dx *= -1;
        }
        if (ball_y >= MAX_BALL_SIZE || ball_y <= 0)
        {
            ball_dy *= -1;
        }

        // Update the paddle position
        if (ball_y > paddle_y1)
        {
            paddle_y1++;
        }
        else if (ball_y < paddle_y1)
        {
            paddle_y1--;
        }

        // Check if the ball has reached the goal
        if (ball_x >= MAX_BALL_SIZE)
        {
            score1++;
            ball_x = MAX_BALL_SIZE / 2;
            ball_y = MAX_BALL_SIZE / 2;
        }
        else if (ball_x <= 0)
        {
            score2++;
            ball_x = MAX_BALL_SIZE / 2;
            ball_y = MAX_BALL_SIZE / 2;
        }

        // Sleep for a while
        sleep(0.1);
    }

    // End of game
    printf("Game over! Final score: %d - %d\n", score1, score2);

    return 0;
}