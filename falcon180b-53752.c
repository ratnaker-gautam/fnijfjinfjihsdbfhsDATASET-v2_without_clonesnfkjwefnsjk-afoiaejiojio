//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot structure
typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
} Robot;

// Initialize the robot
void initRobot(Robot *r) {
    r->x = 0;
    r->y = 0;
    r->theta = 0;
    r->v = 0;
    r->w = 0;
}

// Move the robot
void moveRobot(Robot *r, double dt) {
    // Calculate the distance to travel
    double distance = r->v * dt;

    // Calculate the new position
    r->x += cos(r->theta) * distance;
    r->y += sin(r->theta) * distance;

    // Update the velocity
    r->v -= 0.1 * dt;
    if (r->v < 0) r->v = 0;
}

// Turn the robot
void turnRobot(Robot *r, double dt) {
    // Calculate the angular distance to travel
    double angularDistance = r->w * dt;

    // Calculate the new heading
    r->theta += angularDistance;

    // Update the angular velocity
    r->w -= 0.1 * dt;
    if (r->w < 0) r->w = 0;
}

// Main function
int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot);

    // Run the simulation
    double t = 0;
    while (t < 10) {
        // Move the robot
        moveRobot(&robot, 0.1);

        // Turn the robot
        turnRobot(&robot, 0.1);

        // Print the robot position
        printf("Robot position at t = %f: (%f, %f)\n", t, robot.x, robot.y);

        // Increment the time
        t += 0.1;
    }

    return 0;
}