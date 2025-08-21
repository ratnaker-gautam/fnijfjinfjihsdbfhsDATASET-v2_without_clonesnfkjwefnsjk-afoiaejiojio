//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the robot's state
typedef struct {
    double x;
    double y;
    double theta;
} RobotState;

// Define the robot's commands
typedef enum {
    MOVE_FORWARD,
    MOVE_BACKWARD,
    TURN_LEFT,
    TURN_RIGHT
} RobotCommand;

// Define the robot's movement parameters
#define MOVE_DISTANCE 1.0
#define TURN_ANGLE M_PI / 4.0

// Initialize the robot's state
RobotState robot_state = {0.0, 0.0, 0.0};

// Execute a robot command
void execute_command(RobotCommand command) {
    switch (command) {
        case MOVE_FORWARD:
            robot_state.x += MOVE_DISTANCE * cos(robot_state.theta);
            robot_state.y += MOVE_DISTANCE * sin(robot_state.theta);
            break;
        case MOVE_BACKWARD:
            robot_state.x -= MOVE_DISTANCE * cos(robot_state.theta);
            robot_state.y -= MOVE_DISTANCE * sin(robot_state.theta);
            break;
        case TURN_LEFT:
            robot_state.theta -= TURN_ANGLE;
            break;
        case TURN_RIGHT:
            robot_state.theta += TURN_ANGLE;
            break;
    }
}

// Print the robot's state
void print_state() {
    printf("Robot state: (x, y, theta) = (%.2f, %.2f, %.2f)\n", robot_state.x, robot_state.y, robot_state.theta);
}

int main() {
    // Initialize the robot's commands
    RobotCommand commands[] = {
        MOVE_FORWARD,
        TURN_RIGHT,
        MOVE_FORWARD,
        TURN_LEFT,
        MOVE_FORWARD,
        TURN_RIGHT,
        MOVE_FORWARD,
        TURN_LEFT
    };

    // Execute the robot's commands
    for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        execute_command(commands[i]);
    }

    // Print the robot's state
    print_state();

    return 0;
}