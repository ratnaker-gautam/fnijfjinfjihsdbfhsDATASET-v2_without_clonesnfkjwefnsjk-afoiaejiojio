//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the vehicle's state
typedef enum {
    STOPPED,
    MOVING_FORWARD,
    MOVING_BACKWARD,
    TURNING_LEFT,
    TURNING_RIGHT
} VehicleState;

// Define the remote control's buttons
typedef enum {
    BUTTON_A,
    BUTTON_B,
    BUTTON_C,
    BUTTON_D
} Button;

// Define the vehicle's speed
const int SPEED = 10;

// Create a new vehicle
VehicleState vehicle_state = STOPPED;
int vehicle_x = 0;
int vehicle_y = 0;

// Create a new remote control
Button button_pressed = BUTTON_A;

// Main game loop
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Main game loop
    while (1) {
        // Get the user's input
        char input = getchar();

        // Update the remote control's state
        switch (input) {
            case 'a':
                button_pressed = BUTTON_A;
                break;
            case 'b':
                button_pressed = BUTTON_B;
                break;
            case 'c':
                button_pressed = BUTTON_C;
                break;
            case 'd':
                button_pressed = BUTTON_D;
                break;
        }

        // Update the vehicle's state
        switch (button_pressed) {
            case BUTTON_A:
                if (vehicle_state == STOPPED) {
                    vehicle_state = MOVING_FORWARD;
                } else if (vehicle_state == MOVING_FORWARD) {
                    vehicle_state = STOPPED;
                }
                break;
            case BUTTON_B:
                if (vehicle_state == STOPPED) {
                    vehicle_state = MOVING_BACKWARD;
                } else if (vehicle_state == MOVING_BACKWARD) {
                    vehicle_state = STOPPED;
                }
                break;
            case BUTTON_C:
                if (vehicle_state == STOPPED) {
                    vehicle_state = TURNING_LEFT;
                } else if (vehicle_state == TURNING_LEFT) {
                    vehicle_state = STOPPED;
                }
                break;
            case BUTTON_D:
                if (vehicle_state == STOPPED) {
                    vehicle_state = TURNING_RIGHT;
                } else if (vehicle_state == TURNING_RIGHT) {
                    vehicle_state = STOPPED;
                }
                break;
        }

        // Update the vehicle's position
        switch (vehicle_state) {
            case MOVING_FORWARD:
                vehicle_y += SPEED;
                break;
            case MOVING_BACKWARD:
                vehicle_y -= SPEED;
                break;
            case TURNING_LEFT:
                vehicle_x -= SPEED;
                break;
            case TURNING_RIGHT:
                vehicle_x += SPEED;
                break;
        }

        // Draw the vehicle on the screen
        printf("\n");
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (i == vehicle_y && j == vehicle_x) {
                    printf("V");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    return 0;
}