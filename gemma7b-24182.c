//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20
#define BALL_SIZE 5
#define BORDER_SIZE 2

typedef struct Ball
{
    int x;
    int y;
    int dx;
    int dy;
} Ball;

Ball ball;

void initialize_ball()
{
    ball.x = MAP_WIDTH / 2;
    ball.y = MAP_HEIGHT / 2;
    ball.dx = rand() % 2 ? -1 : 1;
    ball.dy = rand() % 2 ? -1 : 1;
}

void draw_map()
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (x == ball.x && y == ball.y)
            {
                printf("%c", 'O');
            }
            else if (x == BORDER_SIZE || x == MAP_WIDTH - BORDER_SIZE)
            {
                printf("%c", '*');
            }
            else if (y == BORDER_SIZE || y == MAP_HEIGHT - BORDER_SIZE)
            {
                printf("%c", '*');
            }
            else
            {
                printf("%c", '.');
            }
        }

        printf("\n");
    }
}

void update_ball()
{
    ball.x += ball.dx * 0.1;
    ball.y += ball.dy * 0.1;

    if (ball.x >= MAP_WIDTH - BALL_SIZE || ball.x <= BORDER_SIZE)
    {
        ball.dx *= -1;
    }

    if (ball.y >= MAP_HEIGHT - BALL_SIZE || ball.y <= BORDER_SIZE)
    {
        ball.dy *= -1;
    }
}

int main()
{
    initialize_ball();

    while (1)
    {
        draw_map();
        update_ball();
        sleep(0.05);
    }

    return 0;
}