//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

typedef struct Ball
{
    int x, y;
    int dx, dy;
} Ball;

void draw_ball(Ball *ball)
{
    printf("O");
    ball->x++;
    ball->y++;
    if (ball->x >= WIDTH - 1)
    {
        ball->dx *= -1;
    }
    if (ball->y >= HEIGHT - 1)
    {
        ball->dy *= -1;
    }
}

int main()
{
    Ball ball;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    // AI opponent
    int ai_y = HEIGHT / 2 - 1;

    while (1)
    {
        draw_ball(&ball);

        // AI move
        if (ball.y - ai_y > 0)
        {
            ai_y--;
        }
        else if (ball.y - ai_y < 0)
        {
            ai_y++;
        }

        if (ball.x == 0 || ball.x == WIDTH - 1)
        {
            printf("Game Over!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}