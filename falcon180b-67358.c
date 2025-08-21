//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

// Define the robot's position and orientation
typedef struct {
    double x, y, theta;
} Robot;

// Initialize the robot's position and orientation
void initRobot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->theta = 0.0;
}

// Move the robot forward by a given distance
void moveForward(Robot *robot, double distance) {
    double dx = distance * cos(robot->theta);
    double dy = distance * sin(robot->theta);
    robot->x += dx;
    robot->y += dy;
}

// Turn the robot left or right by a given angle
void turn(Robot *robot, double angle) {
    robot->theta += angle;
}

// Generate a random movement command for the robot
void generateRandomMovement(Robot *robot) {
    double distance = rand() % 100 + 1;
    double angle = rand() % 360;
    printf("Moving %.2f units at an angle of %.2f degrees.\n", distance, angle);
    moveForward(robot, distance);
    turn(robot, angle);
}

int main() {
    srand(time(NULL));

    // Initialize the robot's position and orientation
    Robot robot;
    initRobot(&robot);

    // Generate 10 random movements for the robot
    for (int i = 0; i < 10; i++) {
        generateRandomMovement(&robot);
    }

    // Print the robot's final position and orientation
    printf("Final position: (%.2f, %.2f)\n", robot.x, robot.y);
    printf("Final orientation: %.2f degrees\n", robot.theta);

    return 0;
}