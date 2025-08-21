//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 20.0

// Remote Control Vehicle Simulation

typedef struct {
    double x, y, theta;
    double v, omega;
} vehicle;

void move(vehicle *v, double dt) {
    v->x += v->v * cos(v->theta) * dt;
    v->y += v->v * sin(v->theta) * dt;
    v->theta += v->omega * dt;
}

void turn(vehicle *v, double turn_rate) {
    v->omega = turn_rate;
}

void accelerate(vehicle *v, double acceleration) {
    v->v += acceleration;
    if (v->v > MAX_SPEED) {
        v->v = MAX_SPEED;
    }
}

void brake(vehicle *v, double deceleration) {
    v->v -= deceleration;
    if (v->v < 0.0) {
        v->v = 0.0;
    }
}

void remote_control(vehicle *v) {
    printf("Enter commands (f for forward, b for backward, l for left, r for right, s for stop):\n");
    char command;
    while ((command = getchar())!='s') {
        if (command == 'f') {
            accelerate(v, 1.0);
        } else if (command == 'b') {
            accelerate(v, -1.0);
        } else if (command == 'l') {
            turn(v, -PI / 4);
        } else if (command == 'r') {
            turn(v, PI / 4);
        }
    }
}

int main() {
    vehicle v = {0.0, 0.0, 0.0, 0.0, 0.0};
    remote_control(&v);
    move(&v, 1.0);
    printf("Final position: (%lf, %lf, %lf)\n", v.x, v.y, v.theta);
    return 0;
}