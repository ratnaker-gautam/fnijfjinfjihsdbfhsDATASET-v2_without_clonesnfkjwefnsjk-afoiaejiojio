//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Initialize the robot at the origin with zero heading
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Move the robot forward by the given distance
void moveForward(Robot* robot, double distance) {
    robot->x += cos(robot->theta) * distance;
    robot->y += sin(robot->theta) * distance;
}

// Turn the robot left by the given angle
void turnLeft(Robot* robot, double angle) {
    robot->theta -= angle;
    while (robot->theta < 0) {
        robot->theta += 2 * PI;
    }
}

// Turn the robot right by the given angle
void turnRight(Robot* robot, double angle) {
    robot->theta += angle;
    while (robot->theta > 2 * PI) {
        robot->theta -= 2 * PI;
    }
}

// Move the robot in a square pattern
void squarePattern(Robot* robot, double sideLength, int numLaps) {
    double lapLength = sideLength * 4;
    for (int i = 0; i < numLaps; i++) {
        moveForward(robot, lapLength);
        turnRight(robot, PI / 2);
        moveForward(robot, sideLength);
        turnRight(robot, PI / 2);
        moveForward(robot, sideLength);
        turnRight(robot, PI / 2);
        moveForward(robot, sideLength);
        turnRight(robot, PI / 2);
    }
}

int main() {
    // Initialize the robot
    Robot robot;
    initRobot(&robot);

    // Move the robot in a square pattern
    squarePattern(&robot, 1, 5);

    // Print the final position of the robot
    printf("Final position: (%lf, %lf)\n", robot.x, robot.y);

    return 0;
}