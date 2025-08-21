//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 10

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

typedef struct Paddle {
    int x, y;
    int dx, dy;
} Paddle;

Ball ball;
Paddle paddle;

void initialize() {
    srand(time(NULL));

    ball.x = BOARD_SIZE / 2;
    ball.y = BOARD_SIZE - 1;
    ball.dx = (rand() % 2) - 1;
    ball.dy = -1;

    paddle.x = 0;
    paddle.y = BOARD_SIZE - 1;
    paddle.dx = 0;
    paddle.dy = 0;
}

void update() {
    ball.x += ball.dx * 0.1;
    ball.y += ball.dy * 0.1;

    if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= 0) {
        ball.dx *= -1;
    }

    if (ball.y <= 0) {
        ball.dy *= -1;
    }

    if (ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_SIZE && ball.y >= paddle.y) {
        ball.dy *= -1;
    }
}

void draw() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (x == ball.x && y == ball.y) {
                printf("O ");
            } else if (x == paddle.x && y == paddle.y) {
                printf("P ");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        update();
        draw();

        if (ball.y >= BOARD_SIZE - 1) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}