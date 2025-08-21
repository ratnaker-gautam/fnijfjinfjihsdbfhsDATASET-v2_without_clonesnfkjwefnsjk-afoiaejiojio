//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5
#define BALL_SPEED 2

int main()
{
    // Initialize the seed for random numbers
    srand(time(NULL));

    // Create two paddles and the ball
    int paddle1_x = MAX_PADDLE_SIZE / 2;
    int paddle1_y = MAX_PADDLE_SIZE - 1;
    int paddle2_x = MAX_PADDLE_SIZE / 2;
    int paddle2_y = 0;
    int ball_x = MAX_BALL_SIZE / 2;
    int ball_y = MAX_BALL_SIZE / 2;

    // Game loop
    while (1)
    {
        // Move the ball
        ball_x += rand() % BALL_SPEED - BALL_SPEED / 2;
        ball_y += rand() % BALL_SPEED - BALL_SPEED / 2;

        // Check if the ball has hit a paddle
        if (ball_x >= paddle1_x && ball_x <= paddle1_x + MAX_PADDLE_SIZE && ball_y == paddle1_y)
        {
            // Ball bounces off the left paddle
            ball_x *= -1;
        }
        else if (ball_x <= paddle2_x && ball_x >= paddle2_x - MAX_PADDLE_SIZE && ball_y == paddle2_y)
        {
            // Ball bounces off the right paddle
            ball_x *= -1;
        }

        // Check if the ball has reached the border
        if (ball_x < 0 || ball_x >= MAX_PADDLE_SIZE)
        {
            // Ball has reached the border, game over
            break;
        }

        // Update the paddle positions
        if (ball_y > paddle1_y)
        {
            paddle1_y++;
        }
        else if (ball_y < paddle2_y)
        {
            paddle2_y--;
        }

        // Draw the game
        printf("*****************\n");
        printf("  Paddle 1: (%d, %d)\n", paddle1_x, paddle1_y);
        printf("  Paddle 2: (%d, %d)\n", paddle2_x, paddle2_y);
        printf("  Ball: (%d, %d)\n", ball_x, ball_y);
        printf("*****************\n");

        // Sleep for a bit
        sleep(1);
    }

    // Game over message
    printf("Game over!\n");

    return 0;
}