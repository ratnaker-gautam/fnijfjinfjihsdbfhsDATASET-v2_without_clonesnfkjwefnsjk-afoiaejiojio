//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: irregular
/* 
File: physics_simulation.c
Author: [Your Name]
Description: A physics simulation program that models the motion of a ball under the influence of gravity.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81 // m/s^2
#define BALL_RADIUS 0.05 // m
#define BALL_MASS 0.1 // kg
#define AIR_DENSITY 1.2 // kg/m^3
#define DRAG_COEFFICIENT 0.5 // unitless

typedef struct {
    double x, y, z; // position
    double vx, vy, vz; // velocity
    double ax, ay, az; // acceleration
} Ball;

void init_ball(Ball *ball, double x, double y, double z, double vx, double vy, double vz) {
    ball->x = x;
    ball->y = y;
    ball->z = z;
    ball->vx = vx;
    ball->vy = vy;
    ball->vz = vz;
    ball->ax = 0;
    ball->ay = 0;
    ball->az = -GRAVITY;
}

void update_ball(Ball *ball, double dt) {
    double dx = ball->vx * dt;
    double dy = ball->vy * dt;
    double dz = ball->vz * dt - 0.5 * AIR_DENSITY * BALL_RADIUS * BALL_MASS * DRAG_COEFFICIENT * dt * dt;
    ball->x += dx;
    ball->y += dy;
    ball->z += dz;
    ball->vx += ball->ax * dt;
    ball->vy += ball->ay * dt;
    ball->vz += ball->az * dt;
}

void apply_forces(Ball *ball) {
    ball->ax = 0;
    ball->ay = 0;
    ball->az = -GRAVITY;
}

int main() {
    srand(time(NULL));

    Ball ball;
    init_ball(&ball, 0, 0, 10, 0, 0, 0);

    double dt = 0.01;
    int steps = 1000;

    for (int i = 0; i < steps; i++) {
        apply_forces(&ball);
        update_ball(&ball, dt);
        printf("%.2f %.2f %.2f\n", ball.x, ball.y, ball.z);
    }

    return 0;
}