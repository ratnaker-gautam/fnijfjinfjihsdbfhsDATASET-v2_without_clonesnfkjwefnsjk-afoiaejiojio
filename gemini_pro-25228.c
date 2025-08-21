//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int destination;
    int passengers;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

// Initialize the elevators
void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].destination = -1;
        elevators[i].passengers = 0;
    }
}

// Request an elevator
int request_elevator(int floor) {
    // Find the closest elevator
    int closest_elevator = -1;
    int closest_distance = NUM_FLOORS;
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        int distance = abs(elevators[i].floor - floor);
        if (distance < closest_distance) {
            closest_elevator = i;
            closest_distance = distance;
        }
    }

    // If no elevator is available, return -1
    if (closest_elevator == -1) {
        return -1;
    }

    // Add the passenger to the elevator's queue
    elevators[closest_elevator].destination = floor;
    elevators[closest_elevator].passengers++;

    return closest_elevator;
}

// Move the elevators
void move_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        // If the elevator is not moving, continue
        if (elevators[i].destination == -1) {
            continue;
        }

        // Move the elevator towards its destination
        if (elevators[i].floor < elevators[i].destination) {
            elevators[i].floor++;
        } else if (elevators[i].floor > elevators[i].destination) {
            elevators[i].floor--;
        }

        // If the elevator has reached its destination, unload the passengers
        if (elevators[i].floor == elevators[i].destination) {
            elevators[i].passengers = 0;
            elevators[i].destination = -1;
        }
    }
}

// Print the status of the elevators
void print_elevators() {
    printf("Elevators:\n");
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: floor %d, destination %d, passengers %d\n", i, elevators[i].floor, elevators[i].destination, elevators[i].passengers);
    }
}

int main() {
    // Initialize the elevators
    init_elevators();

    // Seed the random number generator
    srand(time(NULL));

    // Run the simulation
    while (1) {
        // Request an elevator for a random floor
        int floor = rand() % NUM_FLOORS;
        int elevator = request_elevator(floor);

        // If no elevator is available, continue
        if (elevator == -1) {
            continue;
        }

        // Move the elevators
        move_elevators();

        // Print the status of the elevators
        print_elevators();
    }

    return 0;
}