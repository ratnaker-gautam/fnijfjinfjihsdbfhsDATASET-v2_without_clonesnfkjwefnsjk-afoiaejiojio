//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.81
#define TIME_STEP 0.01
#define BALL_RADIUS 0.05
#define BALL_MASS 0.1

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Ball;

void init_ball(Ball *ball, double x, double y, double z, double vx, double vy, double vz, double mass) {
    ball->x = x;
    ball->y = y;
    ball->z = z;
    ball->vx = vx;
    ball->vy = vy;
    ball->vz = vz;
    ball->mass = mass;
}

void apply_forces(Ball *ball) {
    ball->ax = 0;
    ball->ay = GRAVITY;
    ball->az = 0;
}

void update_position(Ball *ball, double dt) {
    ball->vx += ball->ax * dt;
    ball->vy += ball->ay * dt;
    ball->vz += ball->az * dt;

    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;
    ball->z += ball->vz * dt;
}

int main() {
    Ball ball;
    init_ball(&ball, 0, 1, 0, 0, 0, 0, BALL_MASS);

    double t = 0;
    while (t < 10) {
        apply_forces(&ball);
        update_position(&ball, TIME_STEP);
        printf("Time: %f, Position: (%f, %f, %f), Velocity: (%f, %f, %f)\n", t, ball.x, ball.y, ball.z, ball.vx, ball.vy, ball.vz);
        t += TIME_STEP;
    }

    return 0;
}