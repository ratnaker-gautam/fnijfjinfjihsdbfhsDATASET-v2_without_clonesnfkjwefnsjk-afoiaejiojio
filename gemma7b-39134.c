//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 20
#define BALL_SIZE 5

typedef struct Ball
{
    int x;
    int y;
    int dx;
    int dy;
} Ball;

Ball ball;

void draw_map()
{
    for (int y = 0; y < MAX_HEIGHT; y++)
    {
        for (int x = 0; x < MAX_WIDTH; x++)
        {
            if (x == ball.x && y == ball.y)
            {
                printf("O ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void update_ball()
{
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x >= MAX_WIDTH - BALL_SIZE || ball.x <= 0)
    {
        ball.dx *= -1;
    }

    if (ball.y >= MAX_HEIGHT - BALL_SIZE || ball.y <= 0)
    {
        ball.dy *= -1;
    }
}

int main()
{
    srand(time(NULL));

    ball.x = rand() % MAX_WIDTH;
    ball.y = rand() % MAX_HEIGHT;
    ball.dx = rand() % 3 - 1;
    ball.dy = rand() % 3 - 1;

    draw_map();

    while (1)
    {
        update_ball();
        draw_map();

        if (ball.x == MAX_WIDTH - BALL_SIZE || ball.x == 0)
        {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}