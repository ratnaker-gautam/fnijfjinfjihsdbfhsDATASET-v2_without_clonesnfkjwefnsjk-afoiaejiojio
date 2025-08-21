//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
    int passengers;
} Elevator;

typedef struct {
    int floor;
    int direction; // 1 for up, -1 for down
} Request;

// Global variables
Elevator elevators[NUM_ELEVATORS];
Request requests[NUM_FLOORS];
int current_time;

// Function declarations
void initialize();
void update();
void print_state();

int main() {
    initialize();

    // Main simulation loop
    while (1) {
        update();
        print_state();
    }

    return 0;
}

void initialize() {
    // Initialize elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = -1;
        elevators[i].direction = 1;
        elevators[i].passengers = 0;
    }

    // Initialize requests
    for (int i = 0; i < NUM_FLOORS; i++) {
        requests[i].floor = i;
        requests[i].direction = 1;
    }

    // Initialize current time
    current_time = 0;
}

void update() {
    // Update elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        // If the elevator is at its destination floor, unload passengers and get a new destination
        if (elevators[i].current_floor == elevators[i].destination_floor) {
            elevators[i].passengers = 0;
            elevators[i].destination_floor = -1;
            
            // Find a new destination floor
            int new_floor = -1;
            for (int j = 0; j < NUM_FLOORS; j++) {
                if (requests[j].direction == elevators[i].direction && requests[j].floor != elevators[i].current_floor) {
                    new_floor = requests[j].floor;
                    break;
                }
            }
            
            // If no new destination floor was found, reverse direction
            if (new_floor == -1) {
                elevators[i].direction *= -1;
            } else {
                elevators[i].destination_floor = new_floor;
            }
        }
        
        // Move the elevator
        elevators[i].current_floor += elevators[i].direction;
    }

    // Update requests
    
    // Update current time
    current_time++;
}

void print_state() {
    // Print the state of the elevators and requests
    printf("Current time: %d\n", current_time);
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: current floor %d, destination floor %d, direction %d, passengers %d\n", i, elevators[i].current_floor, elevators[i].destination_floor, elevators[i].direction, elevators[i].passengers);
    }
    for (int i = 0; i < NUM_FLOORS; i++) {
        printf("Floor %d: request direction %d\n", i, requests[i].direction);
    }
}