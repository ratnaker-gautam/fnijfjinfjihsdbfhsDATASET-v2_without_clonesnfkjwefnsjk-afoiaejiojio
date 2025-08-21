//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define BALL_SIZE 20

typedef struct Ball
{
    int x;
    int y;
    int dx;
    int dy;
} Ball;

Ball ball;

void initializeBall()
{
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 1;
    ball.dx = rand() % 2 - 1;
    ball.dy = -1;
}

void moveBall()
{
    ball.x += ball.dx * 0.05;
    ball.y -= ball.dy * 0.05;

    if (ball.x >= WIDTH - BALL_SIZE || ball.x <= 0)
    {
        ball.dx *= -1;
    }

    if (ball.y <= 0)
    {
        ball.dy *= -1;
    }
}

void drawBall()
{
    printf("*\n");
    for (int y = ball.y; y < HEIGHT; y++)
    {
        for (int x = ball.x; x < WIDTH; x++)
        {
            if (x == ball.x && y == ball.y)
            {
                printf("O ");
            }
            else
            {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main()
{
    initializeBall();

    while (1)
    {
        moveBall();
        drawBall();

        if (ball.y >= HEIGHT - 1)
        {
            printf("Game Over!\n");
            break;
        }

        sleep(0.05);
    }

    return 0;
}