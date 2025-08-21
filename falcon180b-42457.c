//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of a robot
typedef struct {
    double x, y;
    double speed;
    double heading;
    double turnRate;
} Robot;

// Initialize the robot at the origin with zero speed and heading
void initRobot(Robot* robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->speed = 0.0;
    robot->heading = 0.0;
    robot->turnRate = 0.0;
}

// Move the robot forward by the given distance
void moveForward(Robot* robot, double distance) {
    double dx = distance * cos(robot->heading);
    double dy = distance * sin(robot->heading);
    robot->x += dx;
    robot->y += dy;
}

// Turn the robot left or right by the given angle
void turn(Robot* robot, double angle) {
    robot->heading += angle;
}

// Move the robot forward and turn left or right as needed to follow the given path
void followPath(Robot* robot, double* pathX, double* pathY, int pathLength) {
    int i;
    for (i = 0; i < pathLength; i++) {
        double dx = pathX[i] - robot->x;
        double dy = pathY[i] - robot->y;
        double dist = sqrt(dx*dx + dy*dy);
        if (dist > 0.1) { // Don't move if already at the target point
            double angle = atan2(dy, dx);
            double turnAngle = angle - robot->heading;
            while (turnAngle > PI) {
                turnAngle -= 2*PI;
            }
            while (turnAngle < -PI) {
                turnAngle += 2*PI;
            }
            double turnDistance = dist * turnAngle / PI;
            if (turnDistance > 0.1) {
                turn(robot, turnAngle);
                moveForward(robot, turnDistance);
            } else {
                moveForward(robot, dist);
            }
        }
    }
}

// Main function
int main() {
    Robot robot;
    initRobot(&robot);

    // Define the path
    double pathX[] = {0.0, 10.0, 20.0, 30.0};
    double pathY[] = {0.0, 0.0, 10.0, 0.0};
    int pathLength = sizeof(pathX) / sizeof(pathX[0]);

    // Follow the path
    followPath(&robot, pathX, pathY, pathLength);

    // Print the final position of the robot
    printf("Final position: (%lf, %lf)\n", robot.x, robot.y);

    return 0;
}