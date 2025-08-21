//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum speed of the vehicle
#define MAX_SPEED 100

// Define the maximum steering angle
#define MAX_STEERING_ANGLE 30

// Define the maximum acceleration
#define MAX_ACCELERATION 10

// Define the maximum deceleration
#define MAX_DECELERATION 10

// Define the minimum speed
#define MIN_SPEED 0

// Define the minimum steering angle
#define MIN_STEERING_ANGLE -30

// Define the minimum acceleration
#define MIN_ACCELERATION -10

// Define the minimum deceleration
#define MIN_DECELERATION -10

// Define the vehicle's position
struct position {
    int x;
    int y;
};

// Define the vehicle's velocity
struct velocity {
    int x;
    int y;
};

// Define the vehicle's acceleration
struct acceleration {
    int x;
    int y;
};

// Define the vehicle's steering angle
struct steering_angle {
    int angle;
};

// Define the vehicle's state
struct state {
    struct position position;
    struct velocity velocity;
    struct acceleration acceleration;
    struct steering_angle steering_angle;
};

// Initialize the vehicle's state
struct state state = {
    {0, 0},
    {0, 0},
    {0, 0},
    {0}
};

// Update the vehicle's state
void update_state(struct state *state) {
    // Update the vehicle's position
    state->position.x += state->velocity.x;
    state->position.y += state->velocity.y;

    // Update the vehicle's velocity
    state->velocity.x += state->acceleration.x;
    state->velocity.y += state->acceleration.y;

    // Update the vehicle's acceleration
    state->acceleration.x = 0;
    state->acceleration.y = 0;

    // Update the vehicle's steering angle
    state->steering_angle.angle = 0;
}

// Print the vehicle's state
void print_state(struct state *state) {
    printf("Position: (%d, %d)\n", state->position.x, state->position.y);
    printf("Velocity: (%d, %d)\n", state->velocity.x, state->velocity.y);
    printf("Acceleration: (%d, %d)\n", state->acceleration.x, state->acceleration.y);
    printf("Steering angle: %d\n", state->steering_angle.angle);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Main loop
    while (1) {
        // Get the user input
        char input = getchar();

        // Update the vehicle's state based on the user input
        switch (input) {
            case 'w':
                // Accelerate forward
                state.acceleration.y = MAX_ACCELERATION;
                break;
            case 's':
                // Accelerate backward
                state.acceleration.y = MIN_ACCELERATION;
                break;
            case 'a':
                // Turn left
                state.steering_angle.angle = MAX_STEERING_ANGLE;
                break;
            case 'd':
                // Turn right
                state.steering_angle.angle = MIN_STEERING_ANGLE;
                break;
            case 'q':
                // Quit
                return 0;
        }

        // Update the vehicle's state
        update_state(&state);

        // Print the vehicle's state
        print_state(&state);
    }

    return 0;
}