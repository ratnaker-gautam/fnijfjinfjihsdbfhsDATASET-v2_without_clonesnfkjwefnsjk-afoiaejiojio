//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 10

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct Paddle {
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

void initialize(Ball *ball, Paddle *paddle)
{
    ball->x = BOARD_SIZE / 2 - BALL_SIZE / 2;
    ball->y = BOARD_SIZE - BALL_SIZE - 1;
    ball->dx = rand() % 2 - 1;
    ball->dy = -1;

    paddle->x = BOARD_SIZE - PADDLE_SIZE - 1;
    paddle->y = BOARD_SIZE - PADDLE_SIZE - 1;
    paddle->dx = 0;
    paddle->dy = 0;
}

void update(Ball *ball, Paddle *paddle)
{
    ball->x += ball->dx * 0.05;
    ball->y += ball->dy * 0.05;

    if (ball->x < 0 || ball->x >= BOARD_SIZE) {
        ball->dx *= -1;
    }

    if (ball->y < 0) {
        ball->dy *= -1;
    }

    if (ball->x + BALL_SIZE / 2 >= paddle->x && ball->x - BALL_SIZE / 2 <= paddle->x && ball->y >= paddle->y) {
        ball->dy *= -1;
    }

    if (paddle->x < 0) {
        paddle->dx = 1;
    } else if (paddle->x >= BOARD_SIZE - PADDLE_SIZE) {
        paddle->dx = -1;
    }

    paddle->x += paddle->dx * 0.05;
}

int main()
{
    Ball ball;
    Paddle paddle;

    initialize(&ball, &paddle);

    while (1) {
        update(&ball, &paddle);

        printf("%d, %d\n", ball.x, ball.y);
        printf("%d, %d\n", paddle.x, paddle.y);

        if (ball.y >= BOARD_SIZE - BALL_SIZE) {
            break;
        }
    }

    return 0;
}