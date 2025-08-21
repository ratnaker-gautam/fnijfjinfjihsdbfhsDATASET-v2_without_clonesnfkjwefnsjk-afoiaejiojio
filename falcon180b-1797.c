//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define robot movement functions
void moveForward(int speed);
void turnLeft(int speed);
void turnRight(int speed);
void stop();

// Define robot position and orientation
int x, y;
int heading;

// Define robot speed
int speed;

// Define robot movement duration
int duration;

// Define robot movement functions
void moveForward(int speed) {
    printf("Moving forward at %d units per second...\n", speed);
    for (int i = 0; i < speed * duration; i++) {
        x += cos(heading * M_PI / 180);
        y += sin(heading * M_PI / 180);
        printf("Current position: (%d, %d)\n", x, y);
    }
}

void turnLeft(int speed) {
    printf("Turning left at %d degrees per second...\n", speed);
    for (int i = 0; i < speed * duration; i++) {
        heading -= 1;
        printf("Current heading: %d degrees\n", heading);
    }
}

void turnRight(int speed) {
    printf("Turning right at %d degrees per second...\n", speed);
    for (int i = 0; i < speed * duration; i++) {
        heading += 1;
        printf("Current heading: %d degrees\n", heading);
    }
}

void stop() {
    printf("Stopping...\n");
}

// Define main function
int main() {
    // Initialize robot position and orientation
    x = 0;
    y = 0;
    heading = 0;

    // Define robot speed
    speed = 5;

    // Define robot movement duration
    duration = 10;

    // Move forward
    moveForward(speed);

    // Turn left
    turnLeft(speed);

    // Turn right
    turnRight(speed);

    // Stop
    stop();

    return 0;
}