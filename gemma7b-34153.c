//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Claude Shannon
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball
{
    int x, y;
    int dx, dy;
} Ball;

void initializeBall(Ball *ball)
{
    ball->x = rand() % BOARD_SIZE;
    ball->y = rand() % BOARD_SIZE;
    ball->dx = rand() % 2 - 1;
    ball->dy = rand() % 2 - 1;
}

void moveBall(Ball *ball)
{
    ball->x += ball->dx * 0.1;
    ball->y += ball->dy * 0.1;

    if (ball->x >= BOARD_SIZE - BALL_SIZE || ball->x <= 0)
    {
        ball->dx *= -1;
    }

    if (ball->y >= BOARD_SIZE - BALL_SIZE || ball->y <= 0)
    {
        ball->dy *= -1;
    }
}

void drawBoard(Ball *ball)
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            if (x == ball->x && y == ball->y)
            {
                printf("o ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main()
{
    srand(time(NULL));

    Ball ball;
    initializeBall(&ball);

    while (1)
    {
        moveBall(&ball);
        drawBoard(&ball);

        if (ball.x == 0 || ball.x == BOARD_SIZE - BALL_SIZE)
        {
            ball.dy *= -1;
        }

        if (ball.y == 0 || ball.y == BOARD_SIZE - BALL_SIZE)
        {
            ball.dx *= -1;
        }

        sleep(0.1);
    }

    return 0;
}