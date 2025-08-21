//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 3
#define PADDLE_SIZE 5

typedef struct Ball {
    int x, y;
} Ball;

typedef struct Paddle {
    int x, y;
} Paddle;

Ball ball;
Paddle paddle;

void initializeGame() {
    ball.x = BOARD_SIZE / 2;
    ball.y = BOARD_SIZE - 1;
    paddle.x = 0;
    paddle.y = BOARD_SIZE - 1;
}

void moveBall() {
    int dx = rand() % 2 - 1;
    int dy = rand() % 2 - 1;
    ball.x += dx;
    ball.y += dy;
}

void movePaddle() {
    int direction = rand() % 2;
    if (direction == 0) {
        paddle.x--;
    } else {
        paddle.x++;
    }
}

void checkCollisions() {
    if (ball.x + BALL_SIZE > BOARD_SIZE - 1) {
        ball.x = BOARD_SIZE - 1 - BALL_SIZE;
    } else if (ball.x < 0) {
        ball.x = 0;
    }

    if (ball.y < 0) {
        ball.y = 0;
    } else if (ball.y + BALL_SIZE > BOARD_SIZE - 1) {
        ball.y = BOARD_SIZE - 1 - BALL_SIZE;
    }

    if (ball.x == paddle.x && ball.y == paddle.y) {
        moveBall();
    }
}

int main() {
    initializeGame();

    while (1) {
        moveBall();
        movePaddle();
        checkCollisions();

        printf("Ball: (%d, %d), Paddle: (%d, %d)\n", ball.x, ball.y, paddle.x, paddle.y);
    }

    return 0;
}