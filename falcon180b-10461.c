//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: recursive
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

// Define the function to move the robot
void move(Robot* robot, double distance, double direction) {
    // Calculate the new coordinates of the robot
    double newX = robot->x + distance * cos(robot->theta + direction * PI / 2);
    double newY = robot->y + distance * sin(robot->theta + direction * PI / 2);
    double newTheta = robot->theta + direction * PI / 2;

    // Check for obstacles and adjust the movement accordingly
    if (newX < 0 || newX > 100 || newY < 0 || newY > 100) {
        // If there is an obstacle, move half the distance
        distance /= 2;
        direction = -direction;
    }

    // Move the robot
    robot->x = newX;
    robot->y = newY;
    robot->theta = newTheta;
}

// Define the function to rotate the robot
void rotate(Robot* robot, double angle) {
    // Calculate the new theta value
    robot->theta += angle;

    // Normalize the theta value
    while (robot->theta < 0) {
        robot->theta += 2 * PI;
    }
    while (robot->theta >= 2 * PI) {
        robot->theta -= 2 * PI;
    }
}

// Define the main function
int main() {
    // Initialize the robot
    Robot robot = {0, 0, 0};

    // Move the robot forward 50 units
    move(&robot, 50, 1);

    // Rotate the robot 90 degrees to the right
    rotate(&robot, PI / 2);

    // Move the robot forward 50 units
    move(&robot, 50, 1);

    // Rotate the robot 90 degrees to the left
    rotate(&robot, PI / 2);

    // Move the robot forward 50 units
    move(&robot, 50, 1);

    // Rotate the robot 90 degrees to the right
    rotate(&robot, PI / 2);

    // Move the robot forward 50 units
    move(&robot, 50, 1);

    // Print the final position of the robot
    printf("Final position: (%.2f, %.2f, %.2f)\n", robot.x, robot.y, robot.theta);

    return 0;
}