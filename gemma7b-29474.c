//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT - 1;
    int x_paddle_1 = 0;
    int y_paddle_1 = HEIGHT - PADDLE_HEIGHT - 1;
    int x_paddle_2 = WIDTH - PADDLE_WIDTH - 1;
    int y_paddle_2 = HEIGHT - PADDLE_HEIGHT - 1;
    int direction_ball = 1;
    int direction_paddle_1 = 1;
    int direction_paddle_2 = -1;
    int score_1 = 0;
    int score_2 = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (score_1 < 5 && score_2 < 5)
    {
        // Draw the game screen
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x_ball && y == y_ball)
                {
                    printf("O");
                }
                else if (x == x_paddle_1 && y == y_paddle_1)
                {
                    printf("P");
                }
                else if (x == x_paddle_2 && y == y_paddle_2)
                {
                    printf("Q");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Move the ball
        x_ball += direction_ball * BALL_SIZE;
        y_ball -= direction_ball * BALL_SIZE;

        // Move the paddles
        if (direction_paddle_1 == 1)
        {
            y_paddle_1++;
        }
        else if (direction_paddle_1 == -1)
        {
            y_paddle_1--;
        }

        if (direction_paddle_2 == 1)
        {
            y_paddle_2++;
        }
        else if (direction_paddle_2 == -1)
        {
            y_paddle_2--;
        }

        // Check if the ball has hit a paddle
        if (x_ball >= x_paddle_1 && x_ball <= x_paddle_1 + PADDLE_WIDTH && y_ball == y_paddle_1)
        {
            direction_ball = -1;
            score_1++;
        }
        else if (x_ball <= x_paddle_2 && x_ball >= x_paddle_2 - PADDLE_WIDTH && y_ball == y_paddle_2)
        {
            direction_ball = 1;
            score_2++;
        }

        // Check if the ball has hit the wall
        if (x_ball >= WIDTH - BALL_SIZE || x_ball <= 0)
        {
            direction_ball *= -1;
        }
        if (y_ball <= 0)
        {
            direction_ball *= -1;
        }
    }

    // Game over screen
    system("clear");
    printf("Game Over!");
    printf("\n");
    printf("Score 1: %d", score_1);
    printf("\n");
    printf("Score 2: %d", score_2);

    return 0;
}