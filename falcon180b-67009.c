//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the robot's initial position
#define X_INIT 0.0
#define Y_INIT 0.0
#define THETA_INIT 0.0

// Define the robot's final position
#define X_FINAL 1.0
#define Y_FINAL 1.0
#define THETA_FINAL PI / 4

// Define the maximum speed of the robot
#define MAX_SPEED 0.1

// Define the duration of the movement
#define DURATION 5.0

// Define the number of steps in the movement
#define STEPS (DURATION * 1000) / (1 / MAX_SPEED)

typedef struct {
    double x;
    double y;
    double theta;
} robot_t;

void robot_move(robot_t* robot, double v, double omega) {
    double dt = 1 / 1000.0;

    robot->x += v * cos(robot->theta) * dt;
    robot->y += v * sin(robot->theta) * dt;
    robot->theta += omega * dt;
}

void robot_turn(robot_t* robot, double omega) {
    double dt = 1 / 1000.0;

    robot->theta += omega * dt;
}

int main() {
    srand(time(NULL));

    robot_t robot;
    robot.x = X_INIT;
    robot.y = Y_INIT;
    robot.theta = THETA_INIT;

    double v = MAX_SPEED;
    double omega = (THETA_FINAL - THETA_INIT) / DURATION;

    for (int i = 0; i < STEPS; i++) {
        robot_move(&robot, v, omega);
        robot_turn(&robot, omega);
        printf("%.2f %.2f %.2f\n", robot.x, robot.y, robot.theta);
        usleep(1000 * (1 / MAX_SPEED));
    }

    return 0;
}