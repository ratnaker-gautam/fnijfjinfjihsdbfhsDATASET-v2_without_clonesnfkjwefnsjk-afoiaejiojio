//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define robot movement functions
void moveForward(float speed, float distance) {
    printf("Moving forward at %.2f m/s for %.2f meters...\n", speed, distance);
    sleep(1);
}

void turnLeft(float angle) {
    printf("Turning left by %.2f degrees...\n", angle);
    sleep(1);
}

void turnRight(float angle) {
    printf("Turning right by %.2f degrees...\n", angle);
    sleep(1);
}

// Define sensor functions
float getDistance() {
    return rand() % 100;
}

float getAngle() {
    return rand() % 360;
}

// Define main program
int main() {
    srand(time(0));

    float distance = 0;
    float angle = 0;

    while (distance < 100) {
        distance += getDistance();
        angle += getAngle();

        printf("Current position: x=%.2f, y=%.2f\n", distance, angle);

        if (angle > 90 && angle < 270) {
            turnLeft(angle - 90);
        } else if (angle > 270 && angle < 360) {
            turnRight(angle - 270);
        } else if (angle < 90) {
            turnRight(angle + 270);
        }

        moveForward(1, 1);
    }

    return 0;
}