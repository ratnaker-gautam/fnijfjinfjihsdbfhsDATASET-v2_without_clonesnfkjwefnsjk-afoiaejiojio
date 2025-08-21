//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define BALL_SIZE 5

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct Paddle {
    int x;
    int y;
    int w;
    int h;
} Paddle;

Ball ball;
Paddle paddle1;
Paddle paddle2;

void initialize() {
    srand(time(NULL));
    ball.x = BOARD_SIZE / 2;
    ball.y = BOARD_SIZE / 2;
    ball.dx = rand() % 2 - 1;
    ball.dy = rand() % 2 - 1;
    paddle1.x = 0;
    paddle1.y = BOARD_SIZE - paddle1.h;
    paddle2.x = BOARD_SIZE - paddle2.w;
    paddle2.y = 0;
}

void move_ball() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x + ball.dx * 0.05 >= BOARD_SIZE - BALL_SIZE || ball.x + ball.dx * 0.05 <= 0) {
        ball.dx *= -1;
    }

    if (ball.y + ball.dy * 0.05 >= paddle2.y && ball.y + ball.dy * 0.05 <= paddle2.y + paddle2.h) {
        ball.dy *= -1;
    }
}

void move_paddles() {
    if (ball.y < paddle1.y) {
        paddle1.y -= 1;
    } else if (ball.y > paddle1.y + paddle1.h) {
        paddle1.y += 1;
    }

    if (ball.x > paddle2.x) {
        paddle2.x += 1;
    } else if (ball.x < paddle2.x) {
        paddle2.x -= 1;
    }
}

int main() {
    initialize();

    while (1) {
        move_ball();
        move_paddles();

        printf("Ball: (%d, %d)\n", ball.x, ball.y);
        printf("Paddle 1: (%d, %d)\n", paddle1.x, paddle1.y);
        printf("Paddle 2: (%d, %d)\n", paddle2.x, paddle2.y);

        if (ball.x == paddle2.x && ball.y == paddle2.y) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}