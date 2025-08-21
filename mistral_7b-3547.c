//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LX 1.0
#define LY 1.0
#define LZ 1.0
#define MASS 1.0
#define RADIUS 0.1
#define VX_INIT 1.0
#define VY_INIT 2.0
#define VZ_INIT 0.0
#define X0 0.5
#define Y0 0.5
#define Z0 0.5
#define TIME_STEP 0.001
#define MAX_TIME 1.0
#define ELASITY 0.9

typedef struct {
    double x, y, z, vx, vy, vz;
} Ball;

void bounce(Ball *ball, double wall) {
    if (ball->x - RADIUS < 0 || ball->x + RADIUS > wall) {
        ball->vx = -ELASITY * fabs(ball->vx);
    }
}

void update_position(Ball *ball) {
    ball->x += ball->vx * TIME_STEP;
    ball->y += ball->vy * TIME_STEP;
    ball->z += ball->vz * TIME_STEP;
}

void update_velocity(Ball *ball) {
    double dx, dy, dz;

    dx = ball->x + RADIUS;
    dy = ball->y;
    dz = ball->z;

    if (ball->y - RADIUS < 0) {
        ball->vy = -ELASITY * fabs(ball->vy);
        ball->y = 2 * RADIUS - ball->y;
    }

    bounce(ball, LX);
    bounce(ball, LY);

    dx -= ball->x;
    dy -= ball->y;

    ball->vx += (dx / (2 * TIME_STEP)) * ELASITY;
    ball->vy += (dy / (2 * TIME_STEP)) * ELASITY;
}

int main() {
    srand(time(NULL));
    Ball ball = { X0, Y0, Z0, VX_INIT, VY_INIT, VZ_INIT };
    double time = 0.0;

    while (time < MAX_TIME) {
        update_position(&ball);
        update_velocity(&ball);
        time += TIME_STEP;
        printf("Position: (%lf, %lf, %lf), Velocity: (%lf, %lf, %lf), Time: %lf\n", ball.x, ball.y, ball.z, ball.vx, ball.vy, ball.vz, time);
    }

    return 0;
}