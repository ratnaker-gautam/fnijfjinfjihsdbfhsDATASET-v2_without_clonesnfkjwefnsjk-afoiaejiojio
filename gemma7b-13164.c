//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 10

typedef struct Ball
{
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void draw_board()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (ball.x == i && ball.y == j)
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

    if (ball.x >= BOARD_SIZE - 1 || ball.x <= 0)
    {
        ball.dx *= -1;
    }

    if (ball.y >= BOARD_SIZE - 1 || ball.y <= 0)
    {
        ball.dy *= -1;
    }
}

int main()
{
    ball.x = BOARD_SIZE / 2;
    ball.y = BOARD_SIZE / 2;
    ball.dx = 1;
    ball.dy = 1;

    draw_board();

    while (1)
    {
        update_ball();
        draw_board();

        if (ball.x == 0 || ball.x == BOARD_SIZE - 1)
        {
            ball.dy *= -1;
        }

        if (ball.y == 0 || ball.y == BOARD_SIZE - 1)
        {
            ball.dx *= -1;
        }

        if (ball.x == ball.y)
        {
            break;
        }
    }

    printf("GAME OVER!");

    return 0;
}