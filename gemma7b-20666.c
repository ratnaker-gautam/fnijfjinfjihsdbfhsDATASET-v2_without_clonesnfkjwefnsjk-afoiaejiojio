//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

#define BALL_SIZE 5

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void initializeBall() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = rand() % 2 ? 1 : -1;
    ball.dy = rand() % 2 ? 1 : -1;
}

void moveBall() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x < 0 || ball.x >= WIDTH) {
        ball.dx *= -1;
    }

    if (ball.y < 0 || ball.y >= HEIGHT) {
        ball.dy *= -1;
    }
}

void drawBall() {
    printf("(");
    printf("%d, %d)", ball.x, ball.y);
    printf(") ");
}

int main() {
    initializeBall();

    for (int i = 0; i < 1000; i++) {
        moveBall();
        drawBall();
    }

    return 0;
}