//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 20

#define BALL_SIZE 5

int main()
{
    int x, y, dx, dy, ball_x, ball_y, paddle_x, paddle_y, score_1 = 0, score_2 = 0;
    time_t t;

    // Initialize the random number generator
    srand(time(NULL));

    // Set up the game parameters
    dx = 1;
    dy = 1;
    ball_x = WIDTH / 2 - BALL_SIZE / 2;
    ball_y = HEIGHT - BALL_SIZE - 1;
    paddle_x = 0;
    paddle_y = HEIGHT - PADDLE_HEIGHT - 1;

    // Game loop
    while (score_1 < 11 && score_2 < 11)
    {
        // Draw the game screen
        for (y = 0; y < HEIGHT; y++)
        {
            for (x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                {
                    printf("o ");
                }
                else if (x == paddle_x && y == paddle_y)
                {
                    printf("P ");
                }
                else
                {
                    printf(". ");
                }
            }

            printf("\n");
        }

        // Move the ball
        ball_x += dx;
        ball_y -= dy;

        // Check if the ball has hit a paddle
        if (ball_x + BALL_SIZE / 2 >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH && ball_y == paddle_y)
        {
            dx *= -1;
        }

        // Check if the ball has hit the wall
        if (ball_x >= WIDTH - BALL_SIZE / 2 || ball_x <= 0)
        {
            dx *= -1;
        }

        // Check if the ball has reached the top or bottom of the screen
        if (ball_y <= 0)
        {
            dy *= -1;
            score_1++;
        }
        else if (ball_y >= HEIGHT - BALL_SIZE)
        {
            dy *= -1;
            score_2++;
        }

        // Sleep for a bit
        t = time(NULL);
        while (time(NULL) - t < 0.1);
    }

    // Print the final score
    printf("Game Over! Score: %d - %d", score_1, score_2);

    return 0;
}