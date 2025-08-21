//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4
#define MAX_PASSENGERS 100

typedef struct {
    int floor;
    int destination;
    int status; // 0 = idle, 1 = moving, 2 = stopped
} Elevator;

typedef struct {
    int floor;
    int destination;
    int status; // 0 = waiting, 1 = in elevator, 2 = arrived
} Passenger;

// Global variables
Elevator elevators[MAX_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];
int num_floors = 5;
int num_elevators = 2;
int num_passengers = 20;

// Function prototypes
void initialize_simulation();
void update_simulation();
void print_simulation();

int main() {
    // Initialize the simulation
    initialize_simulation();

    // Update the simulation until all passengers have arrived
    while (num_passengers > 0) {
        update_simulation();
    }

    // Print the final state of the simulation
    print_simulation();

    return 0;
}

void initialize_simulation() {
    // Initialize the elevators
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].floor = 0;
        elevators[i].destination = 0;
        elevators[i].status = 0;
    }

    // Initialize the passengers
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].floor = rand() % num_floors;
        passengers[i].destination = rand() % num_floors;
        passengers[i].status = 0;
    }
}

void update_simulation() {
    // Update the elevators
    for (int i = 0; i < num_elevators; i++) {
        // If the elevator is idle, check if there are any passengers waiting on its floor
        if (elevators[i].status == 0) {
            for (int j = 0; j < num_passengers; j++) {
                if (passengers[j].floor == elevators[i].floor && passengers[j].status == 0) {
                    // Add the passenger to the elevator
                    elevators[i].status = 1;
                    passengers[j].status = 1;
                    break;
                }
            }
        }

        // If the elevator is moving, update its position
        if (elevators[i].status == 1) {
            if (elevators[i].floor < elevators[i].destination) {
                elevators[i].floor++;
            } else if (elevators[i].floor > elevators[i].destination) {
                elevators[i].floor--;
            } else {
                // The elevator has reached its destination
                elevators[i].status = 2;
            }
        }

        // If the elevator is stopped, check if there are any passengers waiting to get off
        if (elevators[i].status == 2) {
            for (int j = 0; j < num_passengers; j++) {
                if (passengers[j].destination == elevators[i].floor && passengers[j].status == 1) {
                    // Remove the passenger from the elevator
                    elevators[i].status = 0;
                    passengers[j].status = 2;
                    num_passengers--;
                    break;
                }
            }
        }
    }
}

void print_simulation() {
    // Print the state of the elevators
    printf("Elevators:\n");
    for (int i = 0; i < num_elevators; i++) {
        printf("Elevator %d: floor %d, destination %d, status %d\n", i, elevators[i].floor, elevators[i].destination, elevators[i].status);
    }

    // Print the state of the passengers
    printf("Passengers:\n");
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d: floor %d, destination %d, status %d\n", i, passengers[i].floor, passengers[i].destination, passengers[i].status);
    }
}