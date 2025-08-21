//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: optimized
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot's state
typedef struct {
    double x;
    double y;
    double theta;
} RobotState;

// Define the robot's movement commands
typedef enum {
    MOVE_FORWARD,
    MOVE_BACKWARD,
    TURN_LEFT,
    TURN_RIGHT
} RobotCommand;

// Function to initialize the robot's state
void initRobotState(RobotState *state) {
    state->x = 0.0;
    state->y = 0.0;
    state->theta = 0.0;
}

// Function to execute a robot movement command
void executeCommand(RobotState *state, RobotCommand command) {
    switch (command) {
        case MOVE_FORWARD:
            state->x += 1.0 * cos(state->theta);
            state->y += 1.0 * sin(state->theta);
            break;
        case MOVE_BACKWARD:
            state->x -= 1.0 * cos(state->theta);
            state->y -= 1.0 * sin(state->theta);
            break;
        case TURN_LEFT:
            state->theta -= PI / 2.0;
            break;
        case TURN_RIGHT:
            state->theta += PI / 2.0;
            break;
    }
}

// Function to print the robot's state
void printRobotState(RobotState *state) {
    printf("Robot state: x = %f, y = %f, theta = %f\n", state->x, state->y, state->theta);
}

// Main function
int main() {
    // Initialize the robot's state
    RobotState state;
    initRobotState(&state);

    // Execute a sequence of movement commands
    RobotCommand commands[] = {MOVE_FORWARD, TURN_LEFT, MOVE_FORWARD, TURN_RIGHT, MOVE_FORWARD};
    for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
        executeCommand(&state, commands[i]);
    }

    // Print the robot's final state
    printRobotState(&state);

    return 0;
}