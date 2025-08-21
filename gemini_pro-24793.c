//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot's state
typedef struct {
    int x, y; // Position
    int angle; // Heading
} Robot;

// Initialize the robot's state
void init_robot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->angle = 0;
}

// Move the robot forward
void move_forward(Robot *robot, int distance) {
    robot->x += distance * cos(robot->angle);
    robot->y += distance * sin(robot->angle);
}

// Turn the robot left
void turn_left(Robot *robot, int angle) {
    robot->angle += angle;
}

// Turn the robot right
void turn_right(Robot *robot, int angle) {
    robot->angle -= angle;
}

// Print the robot's state
void print_robot(Robot *robot) {
    printf("Robot's position: (%d, %d)\n", robot->x, robot->y);
    printf("Robot's heading: %d degrees\n", robot->angle);
}

// Main function
int main() {
    // Initialize the robot
    Robot robot;
    init_robot(&robot);

    // Seed the random number generator
    srand(time(NULL));

    // Move the robot randomly for 100 steps
    for (int i = 0; i < 100; i++) {
        // Choose a random action
        int action = rand() % 3;

        switch (action) {
            case 0: // Move forward
                move_forward(&robot, 10);
                break;
            case 1: // Turn left
                turn_left(&robot, 45);
                break;
            case 2: // Turn right
                turn_right(&robot, 45);
                break;
        }

        // Print the robot's state
        print_robot(&robot);
    }

    return 0;
}