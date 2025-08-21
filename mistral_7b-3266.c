//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define BALL_RADIUS 3

typedef struct {
    int x, y;
    double vx, vy;
} Ball;

void updateBall(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    if (ball->y < 0) {
        ball->y = 0;
        ball->vy *= -1;
    }

    if (ball->x < BALL_RADIUS || ball->x > WIDTH - BALL_RADIUS) {
        ball->vx *= -1;
    }
}

void printBoard(Ball ball) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (j == ball.x && i == ball.y) {
                printf("O");
            } else {
                printf("%c", i < HEIGHT / 2 ? '*' : ' ');
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Ball ball;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.vx = rand() % 5 + 1;
    ball.vy = rand() % 5 + 1;

    while (1) {
        updateBall(&ball);
        system("clear");
        printBoard(ball);
        usleep(100000);
    }

    return 0;
}