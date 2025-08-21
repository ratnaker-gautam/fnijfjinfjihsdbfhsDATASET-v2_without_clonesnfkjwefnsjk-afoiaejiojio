//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: funny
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
    int y_ball = HEIGHT / 2;

    int x_paddle_1 = WIDTH - PADDLE_WIDTH - 10;
    int y_paddle_1 = HEIGHT - PADDLE_HEIGHT - 10;

    int x_paddle_2 = 10;
    int y_paddle_2 = HEIGHT - PADDLE_HEIGHT - 10;

    int direction_ball = 1;
    int direction_paddle_1 = -1;
    int direction_paddle_2 = 1;

    time_t t;
    srand(time(NULL));

    while (!((x_ball >= WIDTH - BALL_SIZE) || (x_ball <= 0)))
    {
        t = time(NULL);
        sleep(rand() % 50 / 2);

        x_ball += direction_ball * rand() % 5;
        y_ball += direction_ball * rand() % 5;

        if (x_ball >= x_paddle_1 - BALL_SIZE && x_ball <= x_paddle_1)
        {
            direction_ball *= -1;
            y_ball -= direction_paddle_1;
        }

        if (x_ball <= x_paddle_2 && x_ball >= 0)
        {
            direction_ball *= -1;
            y_ball -= direction_paddle_2;
        }

        printf("\033[2J");
        printf("***********************************************\n");
        printf("  Paddle 1: |-----------------| \n");
        printf("  Paddle 2: |-----------------| \n");
        printf(" Ball:      |%c%c%c| \n", x_ball, y_ball, direction_ball);
        printf("***********************************************\n");
    }

    return 0;
}