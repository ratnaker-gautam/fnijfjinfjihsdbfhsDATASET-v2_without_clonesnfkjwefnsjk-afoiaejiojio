//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define BALL_SIZE 2

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void initialize_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT - 1;
    ball->dx = 1;
    ball->dy = -1;
}

void draw_ball(Ball *ball) {
    printf("O");
    printf(" ");
    for (int i = 0; i < ball->x; i++) {
        printf("=");
    }
    printf("O\n");
}

void move_ball(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x >= WIDTH - BALL_SIZE || ball->x <= 0) {
        ball->dx *= -1;
    }

    if (ball->y <= 0) {
        ball->dy *= -1;
    }
}

int main() {
    Ball ball;
    initialize_ball(&ball);

    for (int i = 0; i < 1000; i++) {
        move_ball(&ball);
        draw_ball(&ball);
    }

    return 0;
}