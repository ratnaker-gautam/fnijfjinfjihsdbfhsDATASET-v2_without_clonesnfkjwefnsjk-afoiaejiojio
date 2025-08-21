//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100

#define BALL_SIZE 10

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT / 2;

    int x_paddle_1 = WIDTH / 4 - PADDLE_WIDTH / 2;
    int y_paddle_1 = HEIGHT - PADDLE_HEIGHT - 10;

    int x_paddle_2 = WIDTH * 3 / 4 - PADDLE_WIDTH / 2;
    int y_paddle_2 = 0;

    int direction = 1;

    time_t t = time(NULL);

    while (1)
    {
        system("clear");

        // Draw the border
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == 0 || x == WIDTH - 1)
                {
                    printf("|");
                }
                else if (y == 0)
                {
                    printf("=");
                }
                else
                {
                    printf(" ");
                }
            }

            printf("\n");
        }

        // Draw the paddles
        printf("  ");
        for (int y = y_paddle_1; y < y_paddle_1 + PADDLE_HEIGHT; y++)
        {
            for (int x = x_paddle_1; x < x_paddle_1 + PADDLE_WIDTH; x++)
            {
                printf("#");
            }

            printf("\n");
        }

        printf("  ");
        for (int y = y_paddle_2; y < y_paddle_2 + PADDLE_HEIGHT; y++)
        {
            for (int x = x_paddle_2; x < x_paddle_2 + PADDLE_WIDTH; x++)
            {
                printf("#");
            }

            printf("\n");
        }

        // Draw the ball
        printf("  ");
        printf("o");

        // Move the ball
        x_ball += direction * BALL_SIZE * time(NULL) - t;
        y_ball -= direction * BALL_SIZE * time(NULL) - t;

        // Check if the ball has hit a paddle
        if (x_ball >= x_paddle_1 && x_ball <= x_paddle_1 + PADDLE_WIDTH && y_ball == y_paddle_1)
        {
            direction *= -1;
        }

        if (x_ball >= x_paddle_2 && x_ball <= x_paddle_2 + PADDLE_WIDTH && y_ball == y_paddle_2)
        {
            direction *= -1;
        }

        // Update the time
        t = time(NULL);

        // Sleep
        sleep(0.05);
    }

    return 0;
}