//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Robot's state
typedef struct {
    int x, y;  // position
    int theta; // orientation in degrees
} Robot;

// Robot's movement
typedef struct {
    int dx, dy;  // displacement
    int dtheta; // rotation
} Movement;

// Random movement generator
Movement random_movement(Robot *robot) {
    Movement movement;
    movement.dx = rand() % 10 - 5;  // -5 to 5
    movement.dy = rand() % 10 - 5;  // -5 to 5
    movement.dtheta = rand() % 360; // 0 to 359
    return movement;
}

// Apply movement to robot
void apply_movement(Robot *robot, Movement *movement) {
    robot->x += movement->dx;
    robot->y += movement->dy;
    robot->theta = (robot->theta + movement->dtheta) % 360; // wrap around 0-359
}

// Print robot's state
void print_robot(Robot *robot) {
    printf("Robot at (%d, %d), facing %d degrees\n", robot->x, robot->y, robot->theta);
}

// Main program
int main() {
    // Initialize robot
    Robot robot = {0, 0, 0};

    // Randomly move the robot 10 times
    for (int i = 0; i < 10; i++) {
        Movement movement = random_movement(&robot);
        apply_movement(&robot, &movement);
        print_robot(&robot);
    }

    return 0;
}