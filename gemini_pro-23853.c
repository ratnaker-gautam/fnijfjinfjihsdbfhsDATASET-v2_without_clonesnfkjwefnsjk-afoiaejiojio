//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Robot movement directions
typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
} Direction;

// Robot state
typedef struct {
    int x;
    int y;
    Direction direction;
} Robot;

// Initialize the robot
void robot_init(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = FORWARD;
}

// Move the robot in the specified direction
void robot_move(Robot *robot, Direction direction) {
    switch (direction) {
        case FORWARD:
            robot->y++;
            break;
        case BACKWARD:
            robot->y--;
            break;
        case LEFT:
            robot->x--;
            break;
        case RIGHT:
            robot->x++;
            break;
    }
}

// Turn the robot in the specified direction
void robot_turn(Robot *robot, Direction direction) {
    switch (direction) {
        case LEFT:
            robot->direction = (robot->direction + 3) % 4;
            break;
        case RIGHT:
            robot->direction = (robot->direction + 1) % 4;
            break;
    }
}

// Print the robot's current position and direction
void robot_print(Robot *robot) {
    printf("Robot is at (%d, %d) facing %s\n", robot->x, robot->y, robot->direction == FORWARD ? "forward" : robot->direction == BACKWARD ? "backward" : robot->direction == LEFT ? "left" : "right");
}

int main() {
    // Initialize the robot
    Robot robot;
    robot_init(&robot);

    // Move the robot forward 10 steps
    for (int i = 0; i < 10; i++) {
        robot_move(&robot, FORWARD);
    }

    // Turn the robot left
    robot_turn(&robot, LEFT);

    // Move the robot forward 5 steps
    for (int i = 0; i < 5; i++) {
        robot_move(&robot, FORWARD);
    }

    // Turn the robot right
    robot_turn(&robot, RIGHT);

    // Move the robot forward 3 steps
    for (int i = 0; i < 3; i++) {
        robot_move(&robot, FORWARD);
    }

    // Print the robot's current position and direction
    robot_print(&robot);

    return 0;
}