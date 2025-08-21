//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

typedef struct Ball
{
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct Paddle
{
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

Ball ball;
Paddle paddle1;
Paddle paddle2;

void initialize()
{
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    paddle1.x = 0;
    paddle1.y = HEIGHT - PADDLE_HEIGHT;
    paddle1.dx = 0;
    paddle1.dy = 0;

    paddle2.x = WIDTH - PADDLE_WIDTH;
    paddle2.y = HEIGHT - PADDLE_HEIGHT;
    paddle2.dx = 0;
    paddle2.dy = 0;
}

void move_ball()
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

void move_paddles()
{
    int direction = rand() % 2;

    switch (direction)
    {
        case 0:
            paddle2.dy = -1;
            break;
        case 1:
            paddle2.dy = 1;
            break;
    }
}

void draw()
{
    system("cls");

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            if (x == ball.x && y == ball.y)
            {
                printf("O");
            }
            else if (x == paddle1.x && y == paddle1.y)
            {
                printf("P");
            }
            else if (x == paddle2.x && y == paddle2.y)
            {
                printf("Q");
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }
}

int main()
{
    initialize();

    while (1)
    {
        move_ball();
        move_paddles();
        draw();

        if (ball.x >= paddle2.x - BALL_SIZE && ball.x <= paddle2.x + BALL_SIZE && ball.y == paddle2.y)
        {
            ball.dx *= -1;
        }

        if (ball.x <= paddle1.x + BALL_SIZE && ball.x >= paddle1.x - BALL_SIZE && ball.y == paddle1.y)
        {
            ball.dx *= -1;
        }

        if (ball.y >= HEIGHT - BALL_SIZE)
        {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}