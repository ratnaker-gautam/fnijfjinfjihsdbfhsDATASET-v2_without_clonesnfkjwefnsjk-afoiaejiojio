//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_SIZE 10
#define PADDLE_SPEED 5

#define BALL_SIZE 5
#define BALL_SPEED 3

int main()
{
    // Initialize the game variables
    int x_paddle_1 = WIDTH / 2 - PADDLE_SIZE;
    int y_paddle_1 = HEIGHT - PADDLE_SIZE - 1;
    int x_paddle_2 = WIDTH / 2;
    int y_paddle_2 = 0;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = BALL_SPEED;
    int ball_dy = BALL_SPEED;
    int score_1 = 0;
    int score_2 = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (score_1 < 11 && score_2 < 11)
    {
        // Draw the game screen
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                {
                    printf("O");
                }
                else if (x == x_paddle_1 && y == y_paddle_1)
                {
                    printf("P");
                }
                else if (x == x_paddle_2 && y == y_paddle_2)
                {
                    printf("P");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check if the ball has hit a paddle
        if (ball_x + BALL_SIZE >= x_paddle_1 && ball_x <= x_paddle_1 + PADDLE_SIZE && ball_y == y_paddle_1)
        {
            ball_dx *= -1;
        }
        else if (ball_x - BALL_SIZE <= x_paddle_2 && ball_x >= x_paddle_2 && ball_y == y_paddle_2)
        {
            ball_dx *= -1;
        }

        // Check if the ball has hit the wall
        if (ball_x >= WIDTH - BALL_SIZE || ball_x <= 0)
        {
            ball_dx *= -1;
        }
        if (ball_y >= HEIGHT - BALL_SIZE)
        {
            score_2++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
            ball_dx = BALL_SPEED;
            ball_dy = BALL_SPEED;
        }

        // Sleep for a bit
        sleep(0.1);
    }

    // Game over
    system("clear");
    printf("Game over! Score: %d - %d", score_1, score_2);
    return 0;
}