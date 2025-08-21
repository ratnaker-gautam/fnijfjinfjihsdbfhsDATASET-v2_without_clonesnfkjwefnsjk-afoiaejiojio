//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y, theta; // position and orientation
    double v, w; // linear and angular velocity
} Robot;

// Initialize the robot at the origin with zero velocity and orientation
void init_robot(Robot* r) {
    r->x = 0;
    r->y = 0;
    r->theta = 0;
    r->v = 0;
    r->w = 0;
}

// Move the robot forward by a given distance
void move_forward(Robot* r, double distance) {
    double dx = cos(r->theta) * distance;
    double dy = sin(r->theta) * distance;
    r->x += dx;
    r->y += dy;
}

// Turn the robot left or right by a given angle
void turn_left(Robot* r, double angle) {
    r->theta -= angle;
}

void turn_right(Robot* r, double angle) {
    r->theta += angle;
}

// Main function to control the robot's movement
int main() {
    Robot r;
    init_robot(&r);

    // Move forward 100 units
    move_forward(&r, 100);

    // Turn left by 90 degrees
    turn_left(&r, PI/2);

    // Move forward another 50 units
    move_forward(&r, 50);

    // Turn right by 180 degrees
    turn_right(&r, PI);

    // Move forward 75 units
    move_forward(&r, 75);

    // Print the final position and orientation of the robot
    printf("Final position: (%lf, %lf)\n", r.x, r.y);
    printf("Final orientation: %lf radians\n", r.theta);

    return 0;
}