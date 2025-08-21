//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

#define BALL_SPEED_X 2
#define BALL_SPEED_Y 2

#define AI_DELAY 50

int main()
{
    // Initialize the game variables
    int x_paddle_1 = WIDTH / 2 - PADDLE_WIDTH / 2;
    int y_paddle_1 = HEIGHT - PADDLE_HEIGHT - 1;
    int x_paddle_2 = WIDTH - PADDLE_WIDTH - 1;
    int y_paddle_2 = HEIGHT - PADDLE_HEIGHT - 1;
    int ball_x = WIDTH / 2 - BALL_SIZE / 2;
    int ball_y = HEIGHT / 2 - BALL_SIZE / 2;
    int ball_speed_x = BALL_SPEED_X;
    int ball_speed_y = BALL_SPEED_Y;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (1)
    {
        // Draw the game screen
        system("clear");
        printf("Press 'q' to quit\n");
        printf("---------------------\n");
        printf("Player 1 (left):\n");
        printf("Paddle: (%d, %d)\n", x_paddle_1, y_paddle_1);
        printf("Ball: (%d, %d)\n", ball_x, ball_y);
        printf("---------------------\n");
        printf("Player 2 (right):\n");
        printf("Paddle: (%d, %d)\n", x_paddle_2, y_paddle_2);
        printf("---------------------\n");

        // Move the ball
        ball_x += ball_speed_x * 0.01 * AI_DELAY;
        ball_y += ball_speed_y * 0.01 * AI_DELAY;

        // Check if the ball has hit a paddle
        if (ball_x + BALL_SIZE / 2 >= x_paddle_2 && ball_x <= x_paddle_2 + PADDLE_WIDTH && ball_y >= y_paddle_2)
        {
            ball_speed_x *= -1;
        }
        else if (ball_x - BALL_SIZE / 2 <= x_paddle_1 && ball_x >= x_paddle_1 && ball_y >= y_paddle_1)
        {
            ball_speed_x *= -1;
        }

        // Check if the ball has hit the wall
        if (ball_x >= WIDTH || ball_x <= 0)
        {
            ball_speed_x *= -1;
        }
        if (ball_y >= HEIGHT || ball_y <= 0)
        {
            ball_speed_y *= -1;
        }

        // Sleep for the next frame
        sleep(0.05);
    }

    return 0;
}