//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4
#define MAX_PASSENGERS 10

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
} Elevator;

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
} Passenger;

Elevator elevators[MAX_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

int main() {
    // Initialize the elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].direction = 1;
    }

    // Initialize the passengers
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].id = i;
        passengers[i].current_floor = rand() % MAX_FLOORS;
        passengers[i].destination_floor = rand() % MAX_FLOORS;
    }

    // Main simulation loop
    while (1) {
        // Update the elevators
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            // If the elevator is idle, assign it to a passenger
            if (elevators[i].destination_floor == -1) {
                for (int j = 0; j < MAX_PASSENGERS; j++) {
                    if (passengers[j].current_floor == elevators[i].current_floor && passengers[j].destination_floor != elevators[i].current_floor) {
                        elevators[i].destination_floor = passengers[j].destination_floor;
                        elevators[i].direction = passengers[j].destination_floor > elevators[i].current_floor ? 1 : -1;
                        break;
                    }
                }
            }

            // If the elevator is not idle, move it
            if (elevators[i].destination_floor != -1) {
                elevators[i].current_floor += elevators[i].direction;

                // If the elevator has reached its destination, unload the passengers
                if (elevators[i].current_floor == elevators[i].destination_floor) {
                    for (int j = 0; j < MAX_PASSENGERS; j++) {
                        if (passengers[j].destination_floor == elevators[i].destination_floor) {
                            passengers[j].current_floor = elevators[i].destination_floor;
                            passengers[j].destination_floor = -1;
                        }
                    }

                    elevators[i].destination_floor = -1;
                }
            }
        }

        // Update the passengers
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            // If the passenger is waiting for an elevator, check if one is available
            if (passengers[i].destination_floor != -1) {
                for (int j = 0; j < MAX_ELEVATORS; j++) {
                    if (elevators[j].current_floor == passengers[i].current_floor && elevators[j].destination_floor == -1) {
                        elevators[j].destination_floor = passengers[i].destination_floor;
                        elevators[j].direction = passengers[i].destination_floor > elevators[j].current_floor ? 1 : -1;
                        break;
                    }
                }
            }
        }

        // Print the current state of the simulation
        printf("Current state of the simulation:\n");
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            printf("Elevator %d: current floor = %d, destination floor = %d, direction = %d\n", elevators[i].id, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction);
        }
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            printf("Passenger %d: current floor = %d, destination floor = %d\n", passengers[i].id, passengers[i].current_floor, passengers[i].destination_floor);
        }
        printf("\n");
    }

    return 0;
}