//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Robot movement control functions
void moveForward(double distance) {
    printf("Moving forward %f units\n", distance);
}

void turnLeft(double angle) {
    printf("Turning left by %f degrees\n", angle);
}

void turnRight(double angle) {
    printf("Turning right by %f degrees\n", angle);
}

void main() {
    // Initialize robot position
    double x = 0.0;
    double y = 0.0;
    double theta = 0.0;

    // Set initial robot position
    setPosition(x, y, theta);

    // Move robot forward
    moveForward(5.0);

    // Turn robot left
    turnLeft(90.0);

    // Move robot forward again
    moveForward(10.0);

    // Turn robot right
    turnRight(180.0);

    // Move robot forward one last time
    moveForward(5.0);

    // Print final robot position
    printf("Final robot position: (%f, %f, %f)\n", x, y, theta);
}

// Helper functions
void setPosition(double x, double y, double theta) {
    printf("Setting initial robot position: (%f, %f, %f)\n", x, y, theta);
}