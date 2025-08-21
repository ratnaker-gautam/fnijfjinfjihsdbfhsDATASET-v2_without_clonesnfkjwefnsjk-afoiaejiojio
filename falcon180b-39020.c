//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's movement functions
void moveForward(int distance) {
    printf("Moving forward %d units.\n", distance);
}

void turnLeft(int angle) {
    printf("Turning left by %d degrees.\n", angle);
}

void turnRight(int angle) {
    printf("Turning right by %d degrees.\n", angle);
}

// Define the robot's sensor functions
int getDistance() {
    return rand() % 100; // Simulate a distance sensor reading between 0 and 99
}

int getAngle() {
    return rand() % 360; // Simulate an angle sensor reading between 0 and 359
}

// Define the robot's decision-making functions
void explore() {
    int distance = getDistance();
    int angle = getAngle();

    if (distance > 50) {
        printf("Obstacle detected! Turning left.\n");
        turnLeft(90);
    } else if (angle < 180) {
        printf("No obstacle detected. Moving forward.\n");
        moveForward(10);
    } else {
        printf("No obstacle detected. Turning right.\n");
        turnRight(90);
    }
}

void followWall() {
    int distance = getDistance();
    int angle = getAngle();

    if (distance > 50) {
        printf("Wall detected! Turning left.\n");
        turnLeft(90);
    } else if (angle < 180) {
        printf("No wall detected. Turning right.\n");
        turnRight(90);
    } else {
        printf("Wall detected. Moving forward.\n");
        moveForward(10);
    }
}

void main() {
    srand(time(NULL));

    printf("Starting robot...\n");

    while (1) {
        explore();
        followWall();
    }

    return 0;
}