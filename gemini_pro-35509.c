//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point position;
    double angle;
} Robot;

Robot robot = {
    .position = {0, 0},
    .angle = 0
};

void moveForward(Robot *robot, double distance) {
    robot->position.x += distance * cos(robot->angle);
    robot->position.y += distance * sin(robot->angle);
}

void turnLeft(Robot *robot, double angle) {
    robot->angle -= angle;
}

void turnRight(Robot *robot, double angle) {
    robot->angle += angle;
}

void printRobotPosition(Robot robot) {
    printf("Robot position: (%f, %f)\n", robot.position.x, robot.position.y);
}

int main() {
    srand(time(NULL));

    // Generate a random path for the robot to follow
    int numCommands = 100;
    double commands[numCommands][2];
    for (int i = 0; i < numCommands; i++) {
        commands[i][0] = (double)rand() / (double)RAND_MAX;
        commands[i][1] = (double)rand() / (double)RAND_MAX;
    }

    // Execute the path
    for (int i = 0; i < numCommands; i++) {
        if (commands[i][0] < 0.5) {
            moveForward(&robot, commands[i][1]);
        } else if (commands[i][0] < 0.75) {
            turnLeft(&robot, commands[i][1]);
        } else {
            turnRight(&robot, commands[i][1]);
        }
        printRobotPosition(robot);
    }

    return 0;
}