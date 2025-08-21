//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: cheerful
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
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT / 2;

    int x_paddle_1 = WIDTH / 2 - PADDLE_SIZE / 2;
    int y_paddle_1 = HEIGHT - PADDLE_SIZE - 10;

    int x_paddle_2 = WIDTH / 2 + PADDLE_SIZE / 2;
    int y_paddle_2 = HEIGHT - PADDLE_SIZE - 10;

    char direction_ball = 'r';

    time_t t = time(NULL);
    srand(t);

    while (1)
    {
        system("clear");

        // Draw the border
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x_ball && y == y_ball)
                {
                    printf("O ");
                }
                else if (x == x_paddle_1 && y == y_paddle_1)
                {
                    printf("P ");
                }
                else if (x == x_paddle_2 && y == y_paddle_2)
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
        switch (direction_ball)
        {
            case 'r':
                x_ball++;
                break;
            case 'l':
                x_ball--;
                break;
            case 'u':
                y_ball--;
                break;
            case 'd':
                y_ball++;
                break;
        }

        // Move the paddles
        if (y_paddle_1 == y_ball)
        {
            direction_ball = 'u';
            y_paddle_1--;
        }
        else if (y_paddle_2 == y_ball)
        {
            direction_ball = 'd';
            y_paddle_2++;
        }

        // Check if the ball has hit a paddle
        if (x_ball == x_paddle_1 || x_ball == x_paddle_2)
        {
            direction_ball = 'r' ^ 'l';
            x_ball = WIDTH / 2;
            y_ball = HEIGHT / 2;
        }

        // Check if the ball has hit the wall
        if (x_ball < 0 || x_ball >= WIDTH)
        {
            direction_ball = 'r' ^ 'l';
            x_ball = WIDTH / 2;
            y_ball = HEIGHT / 2;
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}