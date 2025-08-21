//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 48
#define BALL_SIZE 5

typedef struct Ball
{
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void initializeBall()
{
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - BALL_SIZE - 1;
    ball.dx = -1;
    ball.dy = 1;
}

void moveBall()
{
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x >= WIDTH - BALL_SIZE || ball.x <= 0)
    {
        ball.dx *= -1;
    }

    if (ball.y >= HEIGHT - BALL_SIZE || ball.y <= 0)
    {
        ball.dy *= -1;
    }
}

void drawBall()
{
    printf("*\n");
    for (int y = ball.y; y < ball.y + BALL_SIZE; y++)
    {
        for (int x = ball.x; x < ball.x + BALL_SIZE; x++)
        {
            printf("* ");
        }

        printf("\n");
    }
}

void main()
{
    initializeBall();

    while (1)
    {
        moveBall();
        drawBall();

        if (ball.x >= WIDTH - BALL_SIZE)
        {
            printf("You lose!\n");
            break;
        }
    }

    return 0;
}