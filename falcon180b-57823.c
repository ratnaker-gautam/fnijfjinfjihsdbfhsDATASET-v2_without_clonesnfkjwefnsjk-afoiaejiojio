//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359

// Robot movement parameters
#define DISTANCE_PER_SECOND 0.1
#define TURN_RATE 1.0
#define MAX_SPEED 0.5

// Robot position and orientation
double x = 0.0;
double y = 0.0;
double theta = 0.0;

// Robot movement functions
void moveForward(double distance) {
    double dx = cos(theta) * distance;
    double dy = sin(theta) * distance;
    x += dx;
    y += dy;
}

void turn(double angle) {
    theta += angle;
}

// Main program loop
int main() {
    srand(time(NULL));

    // Initialize robot position and orientation
    x = rand() % 100;
    y = rand() % 100;
    theta = rand() % 360;

    // Run robot movement simulation
    while (1) {
        // Move forward
        moveForward(DISTANCE_PER_SECOND);

        // Turn randomly
        turn(TURN_RATE);

        // Limit robot speed
        if (sqrt(pow(x - 50.0, 2.0) + pow(y - 50.0, 2.0)) > 50.0) {
            x = 50.0;
            y = 50.0;
        }

        // Print robot position and orientation
        printf("Robot position: (%.2f, %.2f)\n", x, y);
        printf("Robot orientation: %.2f degrees\n", theta);

        // Wait for 10 milliseconds
        usleep(10000);
    }

    return 0;
}