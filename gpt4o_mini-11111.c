//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define PI 3.14159
#define MAX_SPEED 100
#define MAX_TURN_ANGLE 90

// Robot structure
typedef struct {
    float x;
    float y;
    float angle; // In degrees
} Robot;

// Function to initialize the robot
void initRobot(Robot* robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->angle = 0.0; // Facing upwards (0 degrees)
}

// Function to move the robot forward
void moveForward(Robot* robot, float distance) {
    robot->x += distance * cos(robot->angle * PI / 180.0);
    robot->y += distance * sin(robot->angle * PI / 180.0);
    printf("Moved forward to position (%.2f, %.2f)\n", robot->x, robot->y);
}

// Function to turn the robot
void turn(Robot* robot, float angle) {
    robot->angle += angle;
    // Keep angle within 0-360 degrees
    if (robot->angle >= 360.0) robot->angle -= 360.0;
    if (robot->angle < 0.0) robot->angle += 360.0;
    printf("Turned to angle: %.2f degrees\n", robot->angle);
}

// Function to simulate random movement
void randomMovement(Robot* robot, int steps) {
    srand(time(NULL));
    for (int i = 0; i < steps; i++) {
        int action = rand() % 3; // 0: forward, 1: turn left, 2: turn right
        float distance, angle;
        switch (action) {
            case 0: // Move forward
                distance = (rand() % MAX_SPEED) / 10.0; // Random distance between 0 and 10
                moveForward(robot, distance);
                break;
            case 1: // Turn left
                angle = (rand() % MAX_TURN_ANGLE) + 1; // Random angle between 1 and 90
                turn(robot, -angle);
                break;
            case 2: // Turn right
                angle = (rand() % MAX_TURN_ANGLE) + 1; // Random angle between 1 and 90
                turn(robot, angle);
                break;
        }
        usleep(500000); // Pause for half a second
    }
}

// Function to display the robot's current position
void displayPosition(Robot* robot) {
    printf("Current Position: (%.2f, %.2f) at angle: %.2f degrees\n", robot->x, robot->y, robot->angle);
}

// Main function
int main() {
    Robot myRobot;
    initRobot(&myRobot);

    printf("Initializing robot...\n");
    displayPosition(&myRobot);

    printf("Starting random movement...\n");
    randomMovement(&myRobot, 10); // Move randomly for 10 steps

    printf("Final position:\n");
    displayPosition(&myRobot);

    return 0;
}