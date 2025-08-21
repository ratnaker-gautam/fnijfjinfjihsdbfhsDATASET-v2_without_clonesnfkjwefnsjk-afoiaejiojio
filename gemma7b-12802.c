//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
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

    ball.x = GRID_SIZE / 2;
    ball.y = GRID_SIZE - 1;
    ball.dx = rand() % 2 - 1;
    ball.dy = -1;

    paddle.x = GRID_SIZE - PADDLE_SIZE / 2;
    paddle.y = GRID_SIZE - 1;
    paddle.dx = 0;
    paddle.dy = 0;
}

void move_ball() {
    ball.x += ball.dx * 0.1;
    ball.y += ball.dy * 0.1;

    if (ball.x < 0 || ball.x >= GRID_SIZE) {
        ball.dx *= -1;
    }

    if (ball.y < 0) {
        ball.dy *= -1;
    }
}

void move_paddle() {
    if (paddle.y < ball.y) {
        paddle.dy = 1;
    } else if (paddle.y > ball.y) {
        paddle.dy = -1;
    } else {
        paddle.dy = 0;
    }

    paddle.x = ball.x - PADDLE_SIZE / 2;
}

void draw_grid() {
    for (int y = 0; y < GRID_SIZE; y++) {
        for (int x = 0; x < GRID_SIZE; x++) {
            if (x == ball.x && y == ball.y) {
                printf("O ");
            } else if (x == paddle.x && y == paddle.y) {
                printf("P ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        move_ball();
        move_paddle();
        draw_grid();

        if (ball.y >= GRID_SIZE - 1) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}