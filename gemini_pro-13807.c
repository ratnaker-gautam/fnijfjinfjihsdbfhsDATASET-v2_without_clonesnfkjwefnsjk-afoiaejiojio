//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Robot structure
typedef struct Robot {
    int x;
    int y;
    int angle;
} Robot;

// Function to move the robot forward
void move_forward(Robot *robot, int distance) {
    robot->x += distance * cos(robot->angle * M_PI / 180);
    robot->y += distance * sin(robot->angle * M_PI / 180);
}

// Function to turn the robot left
void turn_left(Robot *robot, int angle) {
    robot->angle = (robot->angle + angle) % 360;
}

// Function to turn the robot right
void turn_right(Robot *robot, int angle) {
    robot->angle = (robot->angle - angle) % 360;
}

// Function to print the robot's position and angle
void print_robot_info(Robot *robot) {
    printf("Robot position: (%d, %d)\n", robot->x, robot->y);
    printf("Robot angle: %d degrees\n", robot->angle);
}

// Main function
int main() {
    // Create a new robot
    Robot robot = {0, 0, 0};

    // Move the robot forward by 10 units
    move_forward(&robot, 10);

    // Turn the robot left by 90 degrees
    turn_left(&robot, 90);

    // Move the robot forward by 10 units
    move_forward(&robot, 10);

    // Turn the robot right by 90 degrees
    turn_right(&robot, 90);

    // Move the robot forward by 10 units
    move_forward(&robot, 10);

    // Print the robot's position and angle
    print_robot_info(&robot);

    return 0;
}