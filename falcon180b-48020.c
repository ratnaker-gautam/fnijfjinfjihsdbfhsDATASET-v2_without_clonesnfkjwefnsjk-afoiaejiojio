//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct Robot {
    double x, y; // Position
    double theta; // Orientation
    double v, w; // Velocity and angular velocity
} Robot;

// Initialize the robot at the origin with zero velocity and orientation
void initRobot(Robot* r) {
    r->x = 0;
    r->y = 0;
    r->theta = 0;
    r->v = 0;
    r->w = 0;
}

// Move the robot forward by a given distance
void moveForward(Robot* r, double distance) {
    double dx = distance * cos(r->theta);
    double dy = distance * sin(r->theta);
    r->x += dx;
    r->y += dy;
}

// Turn the robot left or right by a given angle
void turn(Robot* r, double angle) {
    r->theta += angle;
}

// Update the position and orientation of the robot based on its velocity and angular velocity
void updateRobot(Robot* r, double dt) {
    r->x += r->v * cos(r->theta) * dt;
    r->y += r->v * sin(r->theta) * dt;
    r->theta += r->w * dt;
}

// Main function to control the movement of the robot
int main() {
    Robot r;
    initRobot(&r);

    // Move forward for 5 seconds
    moveForward(&r, 10);
    updateRobot(&r, 5);

    // Turn left for 3 seconds
    turn(&r, -PI / 2);
    updateRobot(&r, 3);

    // Move forward again for 2 seconds
    moveForward(&r, 5);
    updateRobot(&r, 2);

    return 0;
}