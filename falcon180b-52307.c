//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot's physical properties
#define WHEEL_RADIUS 0.05
#define WHEEL_BASE 0.15
#define WHEEL_SPEED 0.1
#define TURN_RATE 0.05

// Define the robot's position and orientation
struct robot {
    double x, y, theta;
};

void move(struct robot *r, double v, double w) {
    // Update the robot's position and orientation based on its speed and turn rate
    double dt = 0.01;
    double dx = v * cos(r->theta) * dt;
    double dy = v * sin(r->theta) * dt;
    double dtheta = w * dt;
    r->x += dx;
    r->y += dy;
    r->theta += dtheta;
}

void turn(struct robot *r, double w) {
    // Update the robot's orientation based on its turn rate
    double dtheta = w * 0.01;
    r->theta += dtheta;
}

void print_robot(struct robot r) {
    // Print the robot's position and orientation
    printf("Robot is at (%f, %f) facing %f degrees\n", r.x, r.y, r.theta * 180 / PI);
}

int main() {
    // Initialize the robot's position and orientation
    struct robot robot = {0, 0, 0};
    printf("Robot initialized at origin\n");

    // Move the robot forward for 5 seconds
    move(&robot, 0.1, 0);
    sleep(5);

    // Turn the robot left for 3 seconds
    turn(&robot, -0.1);
    sleep(3);

    // Move the robot forward again for 5 seconds
    move(&robot, 0.1, 0);
    sleep(5);

    // Turn the robot right for 3 seconds
    turn(&robot, 0.1);
    sleep(3);

    // Print the robot's final position and orientation
    print_robot(robot);

    return 0;
}