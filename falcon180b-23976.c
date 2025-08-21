//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Drone control functions
void initDrone() {
    printf("Initializing drone...\n");
}

void takeoff() {
    printf("Taking off...\n");
}

void land() {
    printf("Landing...\n");
}

void moveForward(float distance) {
    printf("Moving forward %.2f meters...\n", distance);
}

void moveBackward(float distance) {
    printf("Moving backward %.2f meters...\n", distance);
}

void moveLeft(float distance) {
    printf("Moving left %.2f meters...\n", distance);
}

void moveRight(float distance) {
    printf("Moving right %.2f meters...\n", distance);
}

void turnLeft(float angle) {
    printf("Turning left %.2f degrees...\n", angle);
}

void turnRight(float angle) {
    printf("Turning right %.2f degrees...\n", angle);
}

// Main program
int main() {
    // Initialize drone
    initDrone();

    // Takeoff
    takeoff();

    // Move forward
    moveForward(5.0);

    // Turn left
    turnLeft(90.0);

    // Move backward
    moveBackward(3.0);

    // Turn right
    turnRight(180.0);

    // Move left
    moveLeft(2.5);

    // Land
    land();

    return 0;
}