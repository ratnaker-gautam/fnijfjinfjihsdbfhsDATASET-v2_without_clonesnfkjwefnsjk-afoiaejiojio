//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5
#define BALL_SPEED 2

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create the paddles
    int paddle1_x = MAX_PADDLE_SIZE / 2;
    int paddle1_y = 0;
    int paddle2_x = MAX_PADDLE_SIZE / 2;
    int paddle2_y = MAX_PADDLE_SIZE - 1;

    // Create the ball
    int ball_x = MAX_BALL_SIZE / 2;
    int ball_y = MAX_BALL_SIZE / 2;
    int ball_dx = BALL_SPEED;
    int ball_dy = BALL_SPEED;

    // Game loop
    while (1)
    {
        // Display the game screen
        system("clear");
        printf("   |   |\n");
        printf(" --------------------\n");
        printf(" |     | | | \n");
        printf(" |       | | | \n");
        printf(" |         | | |\n");
        printf(" --------------------\n");
        printf("   |   |\n");

        // Move the ball
        ball_x += ball_dx * 0.05;
        ball_y += ball_dy * 0.05;

        // Check if the ball has hit a paddle
        if (ball_x + ball_dx * 0.05 >= paddle1_x && ball_x + ball_dx * 0.05 <= paddle1_x + MAX_PADDLE_SIZE && ball_y >= paddle1_y)
        {
            ball_dx *= -1;
        }
        else if (ball_x - ball_dx * 0.05 >= paddle2_x && ball_x - ball_dx * 0.05 <= paddle2_x + MAX_PADDLE_SIZE && ball_y <= paddle2_y)
        {
            ball_dx *= -1;
        }

        // Check if the ball has hit the wall
        if (ball_x >= MAX_PADDLE_SIZE || ball_x <= 0)
        {
            ball_dx *= -1;
        }
        if (ball_y >= MAX_BALL_SIZE || ball_y <= 0)
        {
            ball_dy *= -1;
        }

        // Sleep for a bit
        sleep(0.01);
    }

    return 0;
}