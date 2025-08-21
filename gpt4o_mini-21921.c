//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define MAX_STEPS 100
#define PI 3.14159

typedef struct {
    float x;
    float y;
    float angle;  // Robot's current orientation in radians
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->angle = 0.0; // Facing upwards in y direction
}

void moveForward(Robot *robot, float distance) {
    robot->x += distance * cos(robot->angle);
    robot->y += distance * sin(robot->angle);
}

void turn(Robot *robot, float degree) {
    robot->angle += degree * (PI / 180.0); // Convert degree to radians
}

void printStatus(Robot *robot, int step) {
    printf("Step %d: Robot is at (%.2f, %.2f) facing %.2f radians\n", step, robot->x, robot->y, robot->angle);
}

void randomMovement(Robot *robot) {
    srand(time(NULL));
    for (int step = 1; step <= MAX_STEPS; step++) {
        int action = rand() % 3; // Randomly choose between move, turn and stop
        switch (action) {
            case 0: // Move forward with random distance between 1 to 5
                {
                    float distance = 1 + rand() % 5;
                    moveForward(robot, distance);
                    printStatus(robot, step);
                }
                break;
            case 1: // Turn left or right
                {
                    float degree = (rand() % 90) - 45; // Turn an angle between -45 and +45
                    turn(robot, degree);
                    printStatus(robot, step);
                }
                break;
            case 2: // Only status update
                {
                    printStatus(robot, step);
                }
                break;
        }

        usleep(500000); // Sleep for 500 milliseconds
    }
}

int main() {
    Robot robot;
    initializeRobot(&robot);
    randomMovement(&robot);
    return 0;
}