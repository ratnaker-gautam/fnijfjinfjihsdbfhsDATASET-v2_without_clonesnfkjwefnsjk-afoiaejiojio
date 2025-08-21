//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SPEED 5

typedef struct Paddle {
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

Paddle p1;
Paddle p2;
Ball ball;

void initializeGame() {
    p1.x = 0;
    p1.y = MAX_PADDLE_SIZE - 1;
    p1.dx = 0;
    p1.dy = 0;

    p2.x = MAX_PADDLE_SIZE - 1;
    p2.y = 0;
    p2.dx = 0;
    p2.dy = 0;

    ball.x = MAX_PADDLE_SIZE / 2;
    ball.y = MAX_PADDLE_SIZE / 2;
    ball.dx = MAX_BALL_SPEED;
    ball.dy = MAX_BALL_SPEED;
}

void movePaddle(Paddle *paddle) {
    int key = getchar();

    switch (key) {
        case 'w':
            paddle->dy = -1;
            break;
        case 's':
            paddle->dy = 1;
            break;
        default:
            paddle->dy = 0;
            break;
    }
}

void moveBall() {
    ball.x += ball.dx * 0.1;
    ball.y += ball.dy * 0.1;

    if (ball.x > p2.x) {
        ball.dx *= -1;
    } else if (ball.x < p1.x) {
        ball.dx *= -1;
    }

    if (ball.y > p1.y) {
        ball.dy *= -1;
    } else if (ball.y < p2.y) {
        ball.dy *= -1;
    }
}

void updateGame() {
    movePaddle(&p1);
    movePaddle(&p2);
    moveBall();
}

int main() {
    initializeGame();

    while (1) {
        updateGame();

        printf("P1: (%d, %d)\n", p1.x, p1.y);
        printf("P2: (%d, %d)\n", p2.x, p2.y);
        printf("Ball: (%d, %d)\n", ball.x, ball.y);

        if (ball.x == p2.x || ball.x == p1.x) {
            ball.dx *= -1;
        }

        if (ball.y == p1.y || ball.y == p2.y) {
            ball.dy *= -1;
        }

        if (ball.x < 0 || ball.x > MAX_PADDLE_SIZE) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}