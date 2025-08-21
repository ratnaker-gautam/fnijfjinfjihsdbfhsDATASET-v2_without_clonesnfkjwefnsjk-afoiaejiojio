//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: portable
// Elevator Simulation in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Define the elevator struct
typedef struct {
    int current_floor;
    int target_floor;
    bool direction;
    bool moving;
} Elevator;

// Define the elevator buttons struct
typedef struct {
    int floor;
    bool pressed;
} ElevatorButton;

// Define the elevator buttons array
ElevatorButton buttons[10];

// Define the elevator array
Elevator elevators[3];

// Define the simulation loop
void simulate_elevator() {
    while (true) {
        // Check if any buttons are pressed
        for (int i = 0; i < 10; i++) {
            if (buttons[i].pressed) {
                // Find the nearest elevator
                int nearest_elevator = -1;
                int nearest_distance = -1;
                for (int j = 0; j < 3; j++) {
                    int distance = abs(elevators[j].current_floor - buttons[i].floor);
                    if (distance < nearest_distance || nearest_distance == -1) {
                        nearest_distance = distance;
                        nearest_elevator = j;
                    }
                }

                // Set the target floor and direction of the nearest elevator
                elevators[nearest_elevator].target_floor = buttons[i].floor;
                elevators[nearest_elevator].direction = buttons[i].floor > elevators[nearest_elevator].current_floor;
                elevators[nearest_elevator].moving = true;
                buttons[i].pressed = false;
            }
        }

        // Update the elevators
        for (int i = 0; i < 3; i++) {
            if (elevators[i].moving) {
                if (elevators[i].direction) {
                    elevators[i].current_floor++;
                } else {
                    elevators[i].current_floor--;
                }

                if (elevators[i].current_floor == elevators[i].target_floor) {
                    elevators[i].moving = false;
                }
            }
        }

        // Print the elevators
        printf("Elevator 1: %d\n", elevators[0].current_floor);
        printf("Elevator 2: %d\n", elevators[1].current_floor);
        printf("Elevator 3: %d\n", elevators[2].current_floor);

        // Sleep for 1 second
        sleep(1);
    }
}

// Main function
int main() {
    // Initialize the buttons
    for (int i = 0; i < 10; i++) {
        buttons[i].floor = i;
        buttons[i].pressed = false;
    }

    // Initialize the elevators
    for (int i = 0; i < 3; i++) {
        elevators[i].current_floor = 0;
        elevators[i].target_floor = 0;
        elevators[i].direction = false;
        elevators[i].moving = false;
    }

    // Run the simulation
    simulate_elevator();

    return 0;
}