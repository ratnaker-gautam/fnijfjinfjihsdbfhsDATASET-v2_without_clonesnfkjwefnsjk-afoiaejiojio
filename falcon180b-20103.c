//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MAX_TURN_SPEED 200

// Function prototypes
void move(int speed, int turn_speed);
void turn(int turn_speed);
void stop();

int main() {
    int speed = 0, turn_speed = 0;

    // Initialize the robot
    move(speed, turn_speed);

    // Move forward
    speed = MAX_SPEED;
    move(speed, turn_speed);

    // Turn left
    turn_speed = MAX_TURN_SPEED;
    turn(turn_speed);

    // Move backward
    speed = -MAX_SPEED;
    move(speed, turn_speed);

    // Turn right
    turn_speed = -MAX_TURN_SPEED;
    turn(turn_speed);

    // Stop the robot
    stop();

    return 0;
}

// Moves the robot forward with the given speed and turn speed
void move(int speed, int turn_speed) {
    printf("Moving forward with speed %d and turn speed %d\n", speed, turn_speed);
}

// Turns the robot left with the given turn speed
void turn(int turn_speed) {
    printf("Turning left with speed %d\n", turn_speed);
}

// Stops the robot
void stop() {
    printf("Stopping the robot\n");
}