//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Robot's state
enum robot_state {
    IDLE,
    MOVING,
    ROTATING
};

// Robot's direction
enum robot_direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Robot's structure
struct robot {
    int x;
    int y;
    enum robot_direction direction;
    enum robot_state state;
};

// Initialize the robot
void robot_init(struct robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = NORTH;
    robot->state = IDLE;
}

// Move the robot forward
void robot_move_forward(struct robot *robot) {
    switch (robot->direction) {
        case NORTH:
            robot->y++;
            break;
        case EAST:
            robot->x++;
            break;
        case SOUTH:
            robot->y--;
            break;
        case WEST:
            robot->x--;
            break;
    }
}

// Rotate the robot left
void robot_rotate_left(struct robot *robot) {
    switch (robot->direction) {
        case NORTH:
            robot->direction = WEST;
            break;
        case EAST:
            robot->direction = NORTH;
            break;
        case SOUTH:
            robot->direction = EAST;
            break;
        case WEST:
            robot->direction = SOUTH;
            break;
    }
}

// Rotate the robot right
void robot_rotate_right(struct robot *robot) {
    switch (robot->direction) {
        case NORTH:
            robot->direction = EAST;
            break;
        case EAST:
            robot->direction = SOUTH;
            break;
        case SOUTH:
            robot->direction = WEST;
            break;
        case WEST:
            robot->direction = NORTH;
            break;
    }
}

// Get the robot's current position
void robot_get_position(struct robot *robot, int *x, int *y) {
    *x = robot->x;
    *y = robot->y;
}

// Set the robot's current position
void robot_set_position(struct robot *robot, int x, int y) {
    robot->x = x;
    robot->y = y;
}

// Get the robot's current direction
enum robot_direction robot_get_direction(struct robot *robot) {
    return robot->direction;
}

// Set the robot's current direction
void robot_set_direction(struct robot *robot, enum robot_direction direction) {
    robot->direction = direction;
}

// Get the robot's current state
enum robot_state robot_get_state(struct robot *robot) {
    return robot->state;
}

// Set the robot's current state
void robot_set_state(struct robot *robot, enum robot_state state) {
    robot->state = state;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a robot
    struct robot robot;

    // Initialize the robot
    robot_init(&robot);

    // Set the robot's initial position
    robot_set_position(&robot, 0, 0);

    // Set the robot's initial direction
    robot_set_direction(&robot, NORTH);

    // Set the robot's initial state
    robot_set_state(&robot, IDLE);

    // Main loop
    while (1) {
        // Get a random number
        int random_number = rand() % 4;

        // Decide what to do based on the random number
        switch (random_number) {
            case 0:
                // Move the robot forward
                robot_move_forward(&robot);
                break;
            case 1:
                // Rotate the robot left
                robot_rotate_left(&robot);
                break;
            case 2:
                // Rotate the robot right
                robot_rotate_right(&robot);
                break;
            case 3:
                // Do nothing
                break;
        }

        // Print the robot's current position, direction, and state
        int x, y;
        robot_get_position(&robot, &x, &y);
        enum robot_direction direction = robot_get_direction(&robot);
        enum robot_state state = robot_get_state(&robot);
        printf("Robot's position: (%d, %d)\n", x, y);
        printf("Robot's direction: %s\n", direction == NORTH ? "NORTH" : direction == EAST ? "EAST" : direction == SOUTH ? "SOUTH" : "WEST");
        printf("Robot's state: %s\n", state == IDLE ? "IDLE" : state == MOVING ? "MOVING" : "ROTATING");
    }

    return 0;
}