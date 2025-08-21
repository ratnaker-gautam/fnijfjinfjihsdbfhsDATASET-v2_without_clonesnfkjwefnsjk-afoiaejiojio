//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} robot;

void move(robot *r, double v, double w) {
    double delta_x = v * cos(r->theta);
    double delta_y = v * sin(r->theta);
    double delta_theta = w;

    r->x += delta_x;
    r->y += delta_y;
    r->theta += delta_theta;
}

void turn(robot *r, double w) {
    double delta_theta = w;

    r->theta += delta_theta;
}

void forward(robot *r, double distance) {
    double v = distance / (2 * PI * r->theta);

    move(r, v, 0.0);
}

void turn_to(robot *r, double theta) {
    double delta_theta = theta - r->theta;

    while (delta_theta >= PI) {
        delta_theta -= 2 * PI;
    }

    while (delta_theta <= -PI) {
        delta_theta += 2 * PI;
    }

    turn(r, delta_theta);
}

void main() {
    robot r;
    r.x = 0.0;
    r.y = 0.0;
    r.theta = 0.0;

    move(&r, 1.0, 0.0);
    move(&r, 2.0, 0.0);
    turn_to(&r, PI);
    turn(&r, 2.0);
    forward(&r, 3.0);

    printf("Final position: (%.2f, %.2f)\n", r.x, r.y);
}