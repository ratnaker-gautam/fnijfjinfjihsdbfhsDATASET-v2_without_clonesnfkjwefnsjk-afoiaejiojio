//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 20
#define HEIGHT 10
#define TIME_STEPS 100
#define BALL_RADIUS 0.5
#define BALL_MASS 1.0
#define TIME_STEP_SIZE 0.01

typedef struct {
    double x, y, vx, vy;
} Ball;

void bounce_wall(Ball *ball, double wall_x, double wall_y) {
    double normal_vector[2] = {1, 0};
    if (ball->x < wall_x - BALL_RADIUS) {
        ball->vx = -fabs(ball->vx);
        ball->x += 2 * BALL_RADIUS * normal_vector[0];
    }
    if (ball->x > wall_x + WIDTH + BALL_RADIUS) {
        ball->vx = -ball->vx;
        ball->x -= 2 * BALL_RADIUS * normal_vector[0];
    }
    if (ball->y < wall_y - BALL_RADIUS) {
        ball->vy = -fabs(ball->vy);
        ball->y += 2 * BALL_RADIUS * normal_vector[1];
    }
}

void update_ball(Ball *ball) {
    double ax = 0, ay = 0;
    double dx, dy;

    ax = -ball->vx / BALL_MASS;
    ay = -ball->vy / BALL_MASS;

    dx = ax * TIME_STEP_SIZE;
    dy = ay * TIME_STEP_SIZE;

    ball->x += dx;
    ball->y += dy;

    if (ball->x < 0 || ball->x > WIDTH || ball->y < 0 || ball->y > HEIGHT) {
        bounce_wall(ball, ball->x, ball->y);
    }

    ball->vx += ax * TIME_STEP_SIZE;
    ball->vy += ay * TIME_STEP_SIZE;
}

int main() {
    Ball ball = {10, 5, 3, 2};

    for (int i = 0; i < TIME_STEPS; i++) {
        update_ball(&ball);
        printf("Ball position: (%lf, %lf)\n", ball.x, ball.y);
        printf("Ball velocity: (%lf, %lf)\n", ball.vx, ball.vy);
        printf("-------------------------\n");
    }

    return 0;
}