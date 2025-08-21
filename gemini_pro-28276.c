//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

typedef struct {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down, 0 for idle
} Elevator;

// Array of elevators
Elevator elevators[MAX_ELEVATORS];

// Array of floors, each element is a queue of people waiting to go up or down
int floors[MAX_FLOORS][2]; // 0 for up, 1 for down

// Function to initialize the elevator simulation
void initialize() {
    // Initialize elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].direction = 0;
    }

    // Initialize floors
    for (int i = 0; i < MAX_FLOORS; i++) {
        floors[i][0] = 0;
        floors[i][1] = 0;
    }
}

// Function to simulate the elevator movement
void simulate() {
    while (1) {
        // For each elevator
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            // If the elevator is idle
            if (elevators[i].direction == 0) {
                // Check if there are any people waiting on the current floor
                if (floors[elevators[i].current_floor][0] > 0 || floors[elevators[i].current_floor][1] > 0) {
                    // Get the first person in the queue
                    int person = floors[elevators[i].current_floor][0] > 0 ? 0 : 1;
                    // Set the elevator's destination floor
                    elevators[i].destination_floor = person == 0 ? floors[elevators[i].current_floor][0] : floors[elevators[i].current_floor][1];
                    // Set the elevator's direction
                    elevators[i].direction = person == 0 ? 1 : -1;
                }
            }

            // If the elevator is moving
            else {
                // If the elevator has reached its destination floor
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    // Clear the elevator's destination floor
                    elevators[i].destination_floor = -1;
                    // Set the elevator's direction to idle
                    elevators[i].direction = 0;
                }

                // Otherwise, move the elevator one floor in the direction of its destination
                else {
                    elevators[i].current_floor += elevators[i].direction;
                }
            }
        }
    }
}

int main() {
    // Initialize the elevator simulation
    initialize();

    // Simulate the elevator movement
    simulate();

    return 0;
}