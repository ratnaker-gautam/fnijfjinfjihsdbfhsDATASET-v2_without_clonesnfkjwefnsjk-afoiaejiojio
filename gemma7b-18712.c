//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball
{
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void initializeBall(Ball *ball)
{
    ball->x = BOARD_SIZE / 2;
    ball->y = BOARD_SIZE / 2;
    ball->dx = 1;
    ball->dy = 1;
}

void moveBall(Ball *ball)
{
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x >= BOARD_SIZE - BALL_SIZE || ball->x <= 0)
    {
        ball->dx *= -1;
    }

    if (ball->y >= BOARD_SIZE - BALL_SIZE || ball->y <= 0)
    {
        ball->dy *= -1;
    }
}

int main()
{
    Ball ball;
    initializeBall(&ball);

    while (1)
    {
        moveBall(&ball);

        printf("Ball position: (%d, %d)\n", ball.x, ball.y);
    }

    return 0;
}