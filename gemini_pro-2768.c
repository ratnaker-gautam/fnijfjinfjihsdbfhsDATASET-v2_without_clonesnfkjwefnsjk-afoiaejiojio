//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Constants
#define PI 3.14159265
#define SERVO_MIN 544 // microseconds
#define SERVO_MAX 2400 // microseconds

// Global variables
int servo_positions[4]; // Stores the current position of each servo
int target_positions[4]; // Stores the target position of each servo
int servo_speeds[4]; // Stores the speed of each servo
int servo_directions[4]; // Stores the direction of each servo (-1 for clockwise, 1 for counterclockwise)

// Function prototypes
void init_servos();
void set_target_positions(int positions[]);
void set_servo_speeds(int speeds[]);
void set_servo_directions(int directions[]);
void update_servos();
void print_servos();

// Main function
int main() {
    // Initialize the servos
    init_servos();

    // Set the target positions
    int target_positions[4] = {1500, 1500, 1500, 1500};
    set_target_positions(target_positions);

    // Set the servo speeds
    int servo_speeds[4] = {100, 100, 100, 100};
    set_servo_speeds(servo_speeds);

    // Set the servo directions
    int servo_directions[4] = {1, 1, 1, 1};
    set_servo_directions(servo_directions);

    // Update the servos
    update_servos();

    // Print the servo positions
    print_servos();

    return 0;
}

// Function implementations

// Initializes the servos
void init_servos() {
    // Set the initial servo positions
    for (int i = 0; i < 4; i++) {
        servo_positions[i] = 1500;
    }

    // Set the initial servo speeds
    for (int i = 0; i < 4; i++) {
        servo_speeds[i] = 100;
    }

    // Set the initial servo directions
    for (int i = 0; i < 4; i++) {
        servo_directions[i] = 1;
    }
}

// Sets the target positions of the servos
void set_target_positions(int positions[]) {
    for (int i = 0; i < 4; i++) {
        target_positions[i] = positions[i];
    }
}

// Sets the speeds of the servos
void set_servo_speeds(int speeds[]) {
    for (int i = 0; i < 4; i++) {
        servo_speeds[i] = speeds[i];
    }
}

// Sets the directions of the servos
void set_servo_directions(int directions[]) {
    for (int i = 0; i < 4; i++) {
        servo_directions[i] = directions[i];
    }
}

// Updates the servos
void update_servos() {
    for (int i = 0; i < 4; i++) {
        // Calculate the error between the current and target positions
        int error = target_positions[i] - servo_positions[i];

        // Calculate the change in position
        int delta = error * servo_speeds[i] / 100;

        // Apply the change in position
        servo_positions[i] += delta * servo_directions[i];

        // Clamp the servo position to the valid range
        servo_positions[i] = fmax(servo_positions[i], SERVO_MIN);
        servo_positions[i] = fmin(servo_positions[i], SERVO_MAX);
    }
}

// Prints the servo positions
void print_servos() {
    printf("Servo positions:\n");
    for (int i = 0; i < 4; i++) {
        printf("  Servo %d: %d\n", i + 1, servo_positions[i]);
    }
}