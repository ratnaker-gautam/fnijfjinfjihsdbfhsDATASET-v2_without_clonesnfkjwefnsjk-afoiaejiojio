//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 5
#define HEIGHT 5
#define BALL_SIZE 10

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void init_ball() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 1;
    ball.dx = rand() % 2 - 1;
    ball.dy = -1;
}

void draw_ball() {
    printf("O");
    for (int x = ball.x - BALL_SIZE / 2; x < ball.x + BALL_SIZE / 2; x++) {
        for (int y = ball.y - BALL_SIZE / 2; y < ball.y + BALL_SIZE / 2; y++) {
            printf("o");
        }
    }
    printf("\n");
}

void update_ball() {
    ball.x += ball.dx * 0.05;
    ball.y -= ball.dy * 0.05;

    if (ball.x < 0) {
        ball.dx = 1;
    } else if (ball.x >= WIDTH - 1) {
        ball.dx = -1;
    }

    if (ball.y < 0) {
        ball.dy = 1;
    } else if (ball.y >= HEIGHT - 1) {
        ball.dy = -1;
    }
}

int main() {
    init_ball();

    while (1) {
        draw_ball();
        update_ball();
        sleep(0.1);
    }

    return 0;
}