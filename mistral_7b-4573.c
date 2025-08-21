//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 80
#define HEIGHT 40
#define BALL_RADIUS 5
#define TIME_STEP 0.01

typedef struct {
    double x, y, vx, vy;
} Ball;

void wallCollision(Ball *ball, int wall) {
    double new_vx, new_vy;
    switch(wall) {
        case 0: // Left wall
            new_vx = -ball->vx;
            new_vy = ball->vy;
            break;
        case 1: // Right wall
            new_vx = ball->vx;
            new_vy = ball->vy;
            break;
        case 2: // Top wall
            new_vx = ball->vx;
            new_vy = -ball->vy;
            break;
        case 3: // Bottom wall
            new_vx = ball->vx;
            new_vy = ball->vy;
            break;
    }
    ball->vx = new_vx;
    ball->vy = new_vy;
}

void updateBall(Ball *ball) {
    double new_x, new_y, dx, dy;
    dx = ball->vx * TIME_STEP;
    dy = ball->vy * TIME_STEP;

    new_x = ball->x + dx;
    new_y = ball->y + dy;

    if(new_x - BALL_RADIUS < 0 || new_x + BALL_RADIUS > WIDTH) {
        wallCollision(ball, new_x < 0 ? 0 : 1);
    }

    if(new_y - BALL_RADIUS < 0) {
        ball->y = new_y;
        wallCollision(ball, 2);
    }

    ball->x += dx;
    ball->y += dy;
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2, 5, 5};

    while(1) {
        updateBall(&ball);
        printf("Ball position: (%lf, %lf)\n", ball.x, ball.y);
        sleep(0.01);
    }

    return 0;
}