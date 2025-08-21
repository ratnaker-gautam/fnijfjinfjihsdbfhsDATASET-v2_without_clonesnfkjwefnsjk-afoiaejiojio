//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1
#define WHEEL_BASE 0.3
#define MOTOR_SPEED 100

typedef struct {
    double x, y, theta;
} Point;

typedef struct {
    Point p;
    double v, w;
} Robot;

void move(Robot *r, double dt) {
    double vx = r->v * cos(r->p.theta);
    double vy = r->v * sin(r->p.theta);
    double wx = r->w * cos(r->p.theta - PI / 2);
    double wy = r->w * sin(r->p.theta - PI / 2);

    r->p.x += vx * dt;
    r->p.y += vy * dt;
    r->p.theta += wx * dt;

    r->v += wy * dt;
}

void turn(Robot *r, double dt) {
    r->p.theta += r->w * dt;
}

void set_velocity(Robot *r, double v) {
    r->v = v;
}

void set_angular_velocity(Robot *r, double w) {
    r->w = w;
}

int main() {
    Robot r;

    r.p.x = 0;
    r.p.y = 0;
    r.p.theta = 0;
    r.v = 0;
    r.w = 0;

    double dt = 0.01;
    int steps = 1000;

    for (int i = 0; i < steps; i++) {
        move(&r, dt);
        turn(&r, dt);
    }

    printf("Final position: (%lf, %lf, %lf)\n", r.p.x, r.p.y, r.p.theta);

    return 0;
}