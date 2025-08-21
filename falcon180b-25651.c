//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.81
#define TIME_STEP 0.01
#define NUM_BALLS 10

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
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
    ball->az = 0;
}

void apply_forces(Ball *ball) {
    ball->ax = 0;
    ball->ay = GRAVITY;
    ball->az = 0;
}

void update_ball(Ball *ball, double dt) {
    ball->vx += ball->ax * dt;
    ball->vy += ball->ay * dt;
    ball->vz += ball->az * dt;

    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;
    ball->z += ball->vz * dt;
}

int main() {
    Ball balls[NUM_BALLS];

    for (int i = 0; i < NUM_BALLS; i++) {
        init_ball(&balls[i], rand() % 100, rand() % 100, 0, 0, 0, 0);
    }

    while (1) {
        for (int i = 0; i < NUM_BALLS; i++) {
            apply_forces(&balls[i]);
            update_ball(&balls[i], TIME_STEP);

            if (balls[i].y > 100) {
                printf("Ball %d hit the ground!\n", i);
                exit(0);
            }
        }
    }

    return 0;
}