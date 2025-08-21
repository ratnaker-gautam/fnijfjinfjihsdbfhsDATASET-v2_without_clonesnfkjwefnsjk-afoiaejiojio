//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y, theta;
} Robot;

// Initialize the robot at the origin with zero heading
void init_robot(Robot *r) {
    r->x = 0;
    r->y = 0;
    r->theta = 0;
}

// Move the robot forward by a given distance
void move_forward(Robot *r, double distance) {
    double dx = distance * cos(r->theta);
    double dy = distance * sin(r->theta);
    r->x += dx;
    r->y += dy;
}

// Turn the robot left by a given angle
void turn_left(Robot *r, double angle) {
    r->theta -= angle;
    while (r->theta < 0) {
        r->theta += 2 * PI;
    }
}

// Turn the robot right by a given angle
void turn_right(Robot *r, double angle) {
    r->theta += angle;
    while (r->theta >= 2 * PI) {
        r->theta -= 2 * PI;
    }
}

int main() {
    Robot r;
    init_robot(&r);

    // Move forward 100 units
    move_forward(&r, 100);

    // Turn left 90 degrees
    turn_left(&r, PI / 2);

    // Move forward 200 units
    move_forward(&r, 200);

    // Turn right 180 degrees
    turn_right(&r, PI);

    // Move forward 300 units
    move_forward(&r, 300);

    printf("Final position: (%lf, %lf)\n", r.x, r.y);

    return 0;
}