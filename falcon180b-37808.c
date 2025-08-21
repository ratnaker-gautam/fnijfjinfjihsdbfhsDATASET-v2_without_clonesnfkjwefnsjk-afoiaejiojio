//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define robot movement functions
void moveForward(int distance) {
    printf("Moving forward %d units\n", distance);
}

void turnLeft(int angle) {
    printf("Turning left %d degrees\n", angle);
}

void turnRight(int angle) {
    printf("Turning right %d degrees\n", angle);
}

// Define robot control functions
void startRobot() {
    printf("Starting robot...\n");
}

void stopRobot() {
    printf("Stopping robot...\n");
}

void resetRobot() {
    printf("Resetting robot...\n");
}

// Define main program
int main() {
    startRobot();

    // Move robot forward 10 units
    moveForward(10);

    // Turn left by 45 degrees
    turnLeft(45);

    // Move robot forward 5 units
    moveForward(5);

    // Turn right by 90 degrees
    turnRight(90);

    // Move robot forward 20 units
    moveForward(20);

    // Stop robot
    stopRobot();

    // Reset robot
    resetRobot();

    return 0;
}