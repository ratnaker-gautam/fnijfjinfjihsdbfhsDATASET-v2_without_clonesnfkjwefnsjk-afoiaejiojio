//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Define the structure of the robot */
typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
} Robot;

/* Initialize the robot */
void init_robot(Robot* r, double x0, double y0, double theta0, double v0, double w0) {
    r->x = x0;
    r->y = y0;
    r->theta = theta0;
    r->v = v0;
    r->w = w0;
}

/* Move the robot forward */
void move_forward(Robot* r, double distance) {
    double v = r->v;
    double w = r->w;
    double dt = 0.01;
    double dx = v * cos(r->theta) * dt;
    double dy = v * sin(r->theta) * dt;
    double dtheta = w * dt;

    r->x += dx;
    r->y += dy;
    r->theta += dtheta;

    if (sqrt(dx*dx + dy*dy) >= distance) {
        r->v = 0;
        r->w = 0;
    }
}

/* Turn the robot left */
void turn_left(Robot* r, double angle) {
    double w = r->w;
    double dt = 0.01;
    double dtheta = w * dt * angle;

    r->theta += dtheta;

    if (fabs(r->theta) >= angle) {
        r->w = 0;
    }
}

/* Turn the robot right */
void turn_right(Robot* r, double angle) {
    double w = r->w;
    double dt = 0.01;
    double dtheta = w * dt * angle;

    r->theta -= dtheta;

    if (fabs(r->theta) >= angle) {
        r->w = 0;
    }
}

/* Print the current position of the robot */
void print_position(Robot* r) {
    printf("Position: (%.2f, %.2f), Orientation: %.2f\n", r->x, r->y, r->theta);
}

int main() {
    Robot r;
    init_robot(&r, 0, 0, 0, 0, 0);

    move_forward(&r, 5);
    print_position(&r);

    turn_left(&r, 90);
    print_position(&r);

    move_forward(&r, 10);
    print_position(&r);

    turn_right(&r, 180);
    print_position(&r);

    move_forward(&r, 5);
    print_position(&r);

    return 0;
}