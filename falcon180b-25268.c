//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROBOTS 10
#define MAX_ROBOT_SPEED 100

// Define the structure of a robot
typedef struct {
    int x;
    int y;
    int speed;
} Robot;

// Initialize all the robots
void initRobots(Robot* robots) {
    for (int i = 0; i < MAX_ROBOTS; i++) {
        robots[i].x = i * 10;
        robots[i].y = 0;
        robots[i].speed = 0;
    }
}

// Move all the robots
void moveRobots(Robot* robots) {
    for (int i = 0; i < MAX_ROBOTS; i++) {
        if (robots[i].speed > 0) {
            robots[i].x += robots[i].speed;
        } else if (robots[i].speed < 0) {
            robots[i].x -= robots[i].speed;
        }
    }
}

// Change the speed of a robot
void changeRobotSpeed(Robot* robots, int robotId, int newSpeed) {
    if (robotId >= 0 && robotId < MAX_ROBOTS) {
        robots[robotId].speed = newSpeed;
    } else {
        printf("Invalid robot ID: %d\n", robotId);
    }
}

// Get the current position of a robot
void getRobotPosition(Robot* robots, int robotId, int* x, int* y) {
    if (robotId >= 0 && robotId < MAX_ROBOTS) {
        *x = robots[robotId].x;
        *y = robots[robotId].y;
    } else {
        printf("Invalid robot ID: %d\n", robotId);
    }
}

int main() {
    // Initialize all the robots
    Robot robots[MAX_ROBOTS];
    initRobots(robots);

    // Move all the robots
    moveRobots(robots);

    // Change the speed of a robot
    changeRobotSpeed(robots, 1, 50);

    // Get the current position of a robot
    int x, y;
    getRobotPosition(robots, 1, &x, &y);
    printf("Robot 1 is at (%d, %d)\n", x, y);

    return 0;
}