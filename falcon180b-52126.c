//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Struct to hold robot position and orientation
typedef struct {
    double x;
    double y;
    double theta;
} Robot;

// Function to initialize robot position and orientation
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->theta = 0;
}

// Function to move robot forward by distance d
void moveForward(Robot* robot, double d) {
    robot->x += cos(robot->theta) * d;
    robot->y += sin(robot->theta) * d;
}

// Function to turn robot left by angle a
void turnLeft(Robot* robot, double a) {
    robot->theta -= a;
    if (robot->theta < 0) {
        robot->theta += 2 * PI;
    }
}

// Function to turn robot right by angle a
void turnRight(Robot* robot, double a) {
    robot->theta += a;
    if (robot->theta >= 2 * PI) {
        robot->theta -= 2 * PI;
    }
}

// Main function to control robot movement
int main() {
    Robot robot;
    initRobot(&robot);

    double d = 1.0; // Distance to move forward
    double a = PI / 4; // Angle to turn left

    moveForward(&robot, d);
    turnLeft(&robot, a);
    moveForward(&robot, d);
    turnRight(&robot, a);

    printf("Final robot position: (%lf, %lf)\n", robot.x, robot.y);

    return 0;
}