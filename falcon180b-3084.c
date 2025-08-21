//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y, theta;
    double v, w;
} Robot;

// Define the functions for robot movement
void move(Robot* r, double v, double w) {
    r->v = v;
    r->w = w;
}

void turn(Robot* r, double theta) {
    r->theta = theta;
}

void update(Robot* r, double dt) {
    double dx = r->v * cos(r->theta) * dt;
    double dy = r->v * sin(r->theta) * dt;
    double dtheta = r->w * dt;

    r->x += dx;
    r->y += dy;
    r->theta += dtheta;
}

// Define the main function
int main() {
    Robot r;

    // Initialize the robot
    r.x = 0;
    r.y = 0;
    r.theta = 0;

    // Move the robot forward
    move(&r, 1, 0);
    for (int i = 0; i < 10; i++) {
        update(&r, 0.1);
        printf("(%lf, %lf, %lf)\n", r.x, r.y, r.theta);
    }

    // Turn the robot to the left
    turn(&r, PI/2);
    for (int i = 0; i < 10; i++) {
        update(&r, 0.1);
        printf("(%lf, %lf, %lf)\n", r.x, r.y, r.theta);
    }

    // Move the robot backward
    move(&r, -1, 0);
    for (int i = 0; i < 10; i++) {
        update(&r, 0.1);
        printf("(%lf, %lf, %lf)\n", r.x, r.y, r.theta);
    }

    // Turn the robot to the right
    turn(&r, PI/2);
    for (int i = 0; i < 10; i++) {
        update(&r, 0.1);
        printf("(%lf, %lf, %lf)\n", r.x, r.y, r.theta);
    }

    return 0;
}