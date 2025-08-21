//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_RADIUS 5

typedef struct
{
    float x, y;
    float dx, dy;
} Ball;

typedef struct
{
    float x, y;
} Paddle;

void initBall(Ball *ball)
{
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = (rand() % 2) ? 1 : -1;
    ball->dy = (rand() % 2) ? 1 : -1;
}

void initPaddle(Paddle *paddle, int side)
{
    paddle->x = (side == 0) ? 0 : WIDTH - PADDLE_WIDTH;
    paddle->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void updateBall(Ball *ball, Paddle *paddleLeft, Paddle *paddleRight)
{
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x < 0 || ball->x > WIDTH)
    {
        ball->dx *= -1;
    }

    if (ball->y < 0 || ball->y > HEIGHT)
    {
        ball->dy *= -1;
    }

    if (ball->x < paddleLeft->x + PADDLE_WIDTH && ball->y >= paddleLeft->y && ball->y <= paddleLeft->y + PADDLE_HEIGHT)
    {
        ball->dx *= -1;
    }

    if (ball->x > paddleRight->x - PADDLE_WIDTH && ball->y >= paddleRight->y && ball->y <= paddleRight->y + PADDLE_HEIGHT)
    {
        ball->dx *= -1;
    }
}

void updatePaddle(Paddle *paddle, float targetY)
{
    if (targetY > paddle->y + PADDLE_HEIGHT / 2)
    {
        paddle->y += 5;
    }
    else if (targetY < paddle->y + PADDLE_HEIGHT / 2)
    {
        paddle->y -= 5;
    }
}

void aiPaddle(Paddle *paddle, Ball *ball)
{
    float targetY = ball->y - PADDLE_HEIGHT / 2;
    updatePaddle(paddle, targetY);
}

int main()
{
    srand(time(NULL));

    Ball ball;
    Paddle paddleLeft, paddleRight;

    initBall(&ball);
    initPaddle(&paddleLeft, 0);
    initPaddle(&paddleRight, 1);

    while (1)
    {
        updateBall(&ball, &paddleLeft, &paddleRight);
        aiPaddle(&paddleRight, &ball);

        // Draw the game here

        // Check for game over here
    }

    return 0;
}