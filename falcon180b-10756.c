//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the structure of the robot
typedef struct {
    double x; // x-coordinate
    double y; // y-coordinate
    double theta; // angle
} Robot;

// Function to initialize the robot
void initRobot(Robot* robot) {
    srand(time(NULL));
    robot->x = rand() % 100; // Random x-coordinate
    robot->y = rand() % 100; // Random y-coordinate
    robot->theta = rand() % 360; // Random angle
}

// Function to move the robot
void moveRobot(Robot* robot, double dx, double dy) {
    double r = sqrt(dx*dx + dy*dy);
    double alpha = atan2(dy, dx);
    robot->x += r*cos(alpha);
    robot->y += r*sin(alpha);
    robot->theta += alpha;
}

// Function to rotate the robot
void rotateRobot(Robot* robot, double dtheta) {
    robot->theta += dtheta;
}

// Function to print the current state of the robot
void printRobot(Robot* robot) {
    printf("Robot is at (%lf, %lf) with angle %lf degrees\n", robot->x, robot->y, robot->theta*180/PI);
}

// Main function to control the robot
int main() {
    Robot robot;
    initRobot(&robot); // Initialize the robot
    moveRobot(&robot, 50, 50); // Move the robot 50 units in x and y directions
    rotateRobot(&robot, 90); // Rotate the robot 90 degrees
    moveRobot(&robot, 25, 25); // Move the robot 25 units in x and y directions
    printRobot(&robot); // Print the current state of the robot
    return 0;
}