//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Robot struct
typedef struct Robot {
    double x, y, theta; // Position and orientation
    double v, w;        // Linear and angular velocities
} Robot;

// Initialize robot
void robot_init(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->theta = 0.0;
    robot->v = 0.0;
    robot->w = 0.0;
}

// Update robot state
void robot_update(Robot *robot, double dt) {
    robot->x += robot->v * cos(robot->theta) * dt;
    robot->y += robot->v * sin(robot->theta) * dt;
    robot->theta += robot->w * dt;
}

// Set robot velocities
void robot_set_velocities(Robot *robot, double v, double w) {
    robot->v = v;
    robot->w = w;
}

// Main function
int main() {
    // Initialize robot
    Robot robot;
    robot_init(&robot);

    // Set robot velocities
    robot_set_velocities(&robot, 1.0, 0.5);

    // Update robot state for 10 seconds
    double dt = 0.01;
    for (int i = 0; i < 1000; i++) {
        robot_update(&robot, dt);
    }

    // Print robot state
    printf("Robot state: (x, y, theta) = (%.2f, %.2f, %.2f)\n", robot.x, robot.y, robot.theta);

    return 0;
}