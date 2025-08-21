//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    int direction; // 0 = north, 1 = east, 2 = south, 3 = west
} Robot;

void moveRobot(Robot *robot, int steps) {
    switch (robot->direction) {
    case 0: // north
        robot->position.y += steps;
        break;
    case 1: // east
        robot->position.x += steps;
        break;
    case 2: // south
        robot->position.y -= steps;
        break;
    case 3: // west
        robot->position.x -= steps;
        break;
    }
}

void turnRobotLeft(Robot *robot) {
    robot->direction = (robot->direction + 1) % 4;
}

void turnRobotRight(Robot *robot) {
    robot->direction = (robot->direction + 3) % 4;
}

int main() {
    srand(time(NULL));

    Robot robot = { { 0, 0 }, 0 };

    while (1) {
        // Get a random number between 0 and 3.
        int action = rand() % 4;

        switch (action) {
        case 0: // move forward
            moveRobot(&robot, 1);
            break;
        case 1: // turn left
            turnRobotLeft(&robot);
            break;
        case 2: // turn right
            turnRobotRight(&robot);
            break;
        case 3: // stop
            break;
        }

        // Print the robot's position and direction.
        printf("Robot position: (%d, %d)\n", robot.position.x, robot.position.y);
        printf("Robot direction: %d\n", robot.direction);
    }

    return 0;
}