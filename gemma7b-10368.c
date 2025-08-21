//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALL_X 800
#define MAX_BALL_Y 600

#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 10

#define BALL_SPEED_X 5
#define BALL_SPEED_Y 5

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create the ball's position and speed
    int ball_x = MAX_BALL_X / 2;
    int ball_y = MAX_BALL_Y / 2;
    int ball_speed_x = BALL_SPEED_X;
    int ball_speed_y = BALL_SPEED_Y;

    // Create the paddles' positions
    int paddle_1_x = 0;
    int paddle_1_y = MAX_BALL_Y / 2 - PADDLE_HEIGHT / 2;
    int paddle_2_x = MAX_BALL_X - PADDLE_WIDTH - 1;
    int paddle_2_y = MAX_BALL_Y / 2 - PADDLE_HEIGHT / 2;

    // Game loop
    while (1)
    {
        // Draw the game screen
        system("clear");
        printf("   |   |\n");
        printf(" -| -| |\n");
        printf("   |   |\n");
        printf("   |   |\n");
        printf("   |   |\n");
        printf("   |   |\n");
        printf("   |   |\n");
        printf("---------------------\n");
        printf("Ball: (%d, %d)\n", ball_x, ball_y);
        printf("Paddle 1: (%d, %d)\n", paddle_1_x, paddle_1_y);
        printf("Paddle 2: (%d, %d)\n", paddle_2_x, paddle_2_y);

        // Move the ball
        ball_x += ball_speed_x * 0.01;
        ball_y += ball_speed_y * 0.01;

        // Check if the ball has hit a paddle
        if (ball_x + ball_speed_x * 0.01 >= paddle_2_x || ball_x + ball_speed_x * 0.01 <= paddle_1_x)
        {
            ball_speed_x *= -1;
        }

        // Check if the ball has hit the wall
        if (ball_y <= 0 || ball_y >= MAX_BALL_Y)
        {
            ball_speed_y *= -1;
        }

        // Update the paddles' positions
        if (ball_y < paddle_1_y)
        {
            paddle_1_y--;
        }
        else if (ball_y > paddle_2_y)
        {
            paddle_2_y++;
        }

        // Sleep for 0.05 seconds
        sleep(0.05);
    }

    return 0;
}