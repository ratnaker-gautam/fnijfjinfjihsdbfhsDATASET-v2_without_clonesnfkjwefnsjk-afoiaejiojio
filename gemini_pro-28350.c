//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_SIZE 5
#define BALL_SIZE 1

typedef struct {
    int x, y;
} Vector;

typedef struct {
    Vector pos;
    Vector vel;
} Ball;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

int bricks[HEIGHT][WIDTH];
Ball ball;

void init_bricks() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bricks[i][j] = 1;
        }
    }
}

void init_ball() {
    ball.pos.x = WIDTH / 2;
    ball.pos.y = HEIGHT / 2;
    ball.vel.x = 1;
    ball.vel.y = 1;
}

void move_ball() {
    ball.pos.x += ball.vel.x;
    ball.pos.y += ball.vel.y;

    if (ball.pos.x < 0 || ball.pos.x >= WIDTH) {
        ball.vel.x *= -1;
    }
    if (ball.pos.y < 0) {
        ball.vel.y *= -1;
    }
    if (ball.pos.y >= HEIGHT) {
        init_ball();
    }
}

void draw_ball() {
    printf("@");
}

void draw_bricks() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bricks[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void main() {
    init_bricks();
    init_ball();

    while (1) {
        move_ball();
        draw_ball();
        draw_bricks();
    }
}