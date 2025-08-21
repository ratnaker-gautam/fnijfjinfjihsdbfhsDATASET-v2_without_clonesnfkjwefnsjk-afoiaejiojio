//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to move the robot forward
void moveForward(int distance) {
    int steps = distance / 5;
    int i;
    for (i = 0; i < steps; i++) {
        printf("Forward ");
    }
    printf("\n");
}

// Function to move the robot backward
void moveBackward(int distance) {
    int steps = distance / 5;
    int i;
    for (i = 0; i < steps; i++) {
        printf("Backward ");
    }
    printf("\n");
}

// Function to turn the robot left
void turnLeft(int angle) {
    int steps = angle / 30;
    int i;
    for (i = 0; i < steps; i++) {
        printf("Left ");
    }
    printf("\n");
}

// Function to turn the robot right
void turnRight(int angle) {
    int steps = angle / 30;
    int i;
    for (i = 0; i < steps; i++) {
        printf("Right ");
    }
    printf("\n");
}

int main() {
    srand(time(0)); // Seed the random number generator

    // Move the robot forward for a random distance
    int distance = rand() % 50 + 1;
    printf("Moving forward for %d steps\n", distance);
    moveForward(distance);

    // Turn the robot left for a random angle
    int angle = rand() % 360 + 1;
    printf("Turning left for %d degrees\n", angle);
    turnLeft(angle);

    // Move the robot backward for a random distance
    distance = rand() % 50 + 1;
    printf("Moving backward for %d steps\n", distance);
    moveBackward(distance);

    // Turn the robot right for a random angle
    angle = rand() % 360 + 1;
    printf("Turning right for %d degrees\n", angle);
    turnRight(angle);

    return 0;
}