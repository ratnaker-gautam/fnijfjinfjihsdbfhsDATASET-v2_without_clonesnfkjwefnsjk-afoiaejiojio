//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the robot's position and orientation
struct robot_state {
    double x, y, theta;
};

// Define the robot's movement functions
void move_forward(struct robot_state* state, double distance) {
    state->x += cos(state->theta) * distance;
    state->y += sin(state->theta) * distance;
}

void turn_left(struct robot_state* state, double angle) {
    state->theta -= angle;
}

void turn_right(struct robot_state* state, double angle) {
    state->theta += angle;
}

// Define the main program
int main() {
    // Initialize the robot's position and orientation
    struct robot_state state = {0, 0, 0};

    // Move the robot forward 10 meters
    move_forward(&state, 10);

    // Turn the robot left by 90 degrees
    turn_left(&state, PI / 2);

    // Move the robot forward 5 meters
    move_forward(&state, 5);

    // Turn the robot right by 45 degrees
    turn_right(&state, PI / 4);

    // Move the robot forward another 10 meters
    move_forward(&state, 10);

    // Print the robot's final position and orientation
    printf("Robot's final position: (%.2f, %.2f)\n", state.x, state.y);
    printf("Robot's final orientation: %.2f degrees\n", state.theta * 180 / PI);

    return 0;
}