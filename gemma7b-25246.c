//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1

#define BALL_SPEED 5
#define PADDLE_SPEED 3

#define WIDTH 80
#define HEIGHT 20

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT - 1;
    int x_paddle1 = 0;
    int y_paddle1 = HEIGHT - 1;
    int x_paddle2 = WIDTH - 1;
    int y_paddle2 = HEIGHT - 1;

    char direction = 'r';

    time_t t = time(NULL);
    srand(t);

    while (!((x_ball == x_paddle1) && (y_ball == y_paddle1)) || ((x_ball == x_paddle2) && (y_ball == y_paddle2)))
    {
        int rand_move = rand() % 2;

        switch (direction)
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

        if (x_ball >= WIDTH)
        {
            direction = 'l';
        }
        else if (x_ball <= 0)
        {
            direction = 'r';
        }

        if (y_ball >= HEIGHT)
        {
            direction = 'u';
        }
        else if (y_ball <= 0)
        {
            direction = 'd';
        }

        if (rand_move == 0)
        {
            if (x_paddle2 == x_ball)
            {
                if (y_paddle2 > y_ball)
                {
                    y_paddle2--;
                }
                else
                {
                    y_paddle2++;
                }
            }
        }

        system("clear");
        printf("-------------------------\n");
        printf("           /\n");
        printf("          ||\n");
        printf("          \__)\n");
        printf("-------------------------\n");
        printf("   Ball: (%d, %d)\n", x_ball, y_ball);
        printf("Paddle 1: (%d, %d)\n", x_paddle1, y_paddle1);
        printf("Paddle 2: (%d, %d)\n", x_paddle2, y_paddle2);
        printf("Direction: %c\n", direction);
        printf("-------------------------\n");
        sleep(1);
    }

    return 0;
}