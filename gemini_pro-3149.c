//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROBOT_MAX_SPEED 10
#define ROBOT_MIN_SPEED 0
#define ROBOT_MAX_ANGLE 180
#define ROBOT_MIN_ANGLE 0
#define ROBOT_MAX_DISTANCE 100
#define ROBOT_MIN_DISTANCE 0

// Define the robot's state
typedef struct {
    int x;
    int y;
    int angle;
    int speed;
} RobotState;

// Initialize the robot's state
RobotState robot_state = {
    .x = 0,
    .y = 0,
    .angle = 0,
    .speed = 0
};

// Function to move the robot forward
void move_forward(RobotState *state, int distance) {
    // Check if the distance is valid
    if (distance < ROBOT_MIN_DISTANCE || distance > ROBOT_MAX_DISTANCE) {
        printf("Invalid distance: %d\n", distance);
        return;
    }

    // Calculate the new position of the robot
    state->x += distance * cos(state->angle * M_PI / 180);
    state->y += distance * sin(state->angle * M_PI / 180);
}

// Function to turn the robot left
void turn_left(RobotState *state, int angle) {
    // Check if the angle is valid
    if (angle < ROBOT_MIN_ANGLE || angle > ROBOT_MAX_ANGLE) {
        printf("Invalid angle: %d\n", angle);
        return;
    }

    // Calculate the new angle of the robot
    state->angle = (state->angle + angle) % 360;
}

// Function to turn the robot right
void turn_right(RobotState *state, int angle) {
    // Check if the angle is valid
    if (angle < ROBOT_MIN_ANGLE || angle > ROBOT_MAX_ANGLE) {
        printf("Invalid angle: %d\n", angle);
        return;
    }

    // Calculate the new angle of the robot
    state->angle = (state->angle - angle) % 360;
}

// Function to set the robot's speed
void set_speed(RobotState *state, int speed) {
    // Check if the speed is valid
    if (speed < ROBOT_MIN_SPEED || speed > ROBOT_MAX_SPEED) {
        printf("Invalid speed: %d\n", speed);
        return;
    }

    // Set the robot's speed
    state->speed = speed;
}

// Function to print the robot's state
void print_state(RobotState *state) {
    printf("Robot state:\n");
    printf("    x: %d\n", state->x);
    printf("    y: %d\n", state->y);
    printf("    angle: %d\n", state->angle);
    printf("    speed: %d\n", state->speed);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the robot's state
    RobotState robot_state;

    // Initialize the robot's state
    robot_state.x = 0;
    robot_state.y = 0;
    robot_state.angle = 0;
    robot_state.speed = 0;

    // Print the robot's initial state
    print_state(&robot_state);

    // Move the robot forward
    move_forward(&robot_state, 50);

    // Turn the robot left
    turn_left(&robot_state, 90);

    // Move the robot forward
    move_forward(&robot_state, 50);

    // Turn the robot right
    turn_right(&robot_state, 90);

    // Set the robot's speed
    set_speed(&robot_state, 5);

    // Print the robot's final state
    print_state(&robot_state);

    return 0;
}