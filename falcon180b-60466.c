//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100

// Define robot position and orientation
struct {
    double x, y;
    double theta;
} robot;

// Define robot movement parameters
struct {
    double v, w;
} motion;

// Define robot sensors
struct {
    double range;
    double bearing;
} sensor;

// Define robot control functions
void move(double dt) {
    double dx = motion.v * cos(robot.theta);
    double dy = motion.v * sin(robot.theta);
    robot.x += dx * dt;
    robot.y += dy * dt;
    robot.theta += motion.w * dt;
}

void sense(double dt) {
    double range = sqrt(pow(robot.x - sensor.range * cos(sensor.bearing), 2) + pow(robot.y - sensor.range * sin(sensor.bearing), 2));
    if (range < 1.0) {
        printf("Obstacle detected at (%g, %g)\n", robot.x, robot.y);
        exit(1);
    }
}

// Define robot control loop
int main() {
    srand(time(NULL));

    // Initialize robot position and orientation
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;

    // Initialize robot movement parameters
    motion.v = MAX_SPEED;
    motion.w = 0.0;

    // Initialize robot sensors
    sensor.range = 10.0;
    sensor.bearing = rand() % 360;

    // Run robot control loop
    while (1) {
        // Move robot
        move(0.1);

        // Sense environment
        sense(0.1);
    }

    return 0;
}