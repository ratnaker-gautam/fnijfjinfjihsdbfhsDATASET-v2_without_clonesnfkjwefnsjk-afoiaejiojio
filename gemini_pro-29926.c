//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

// Define the states of an elevator
typedef enum {
    ELEVATOR_IDLE,
    ELEVATOR_MOVING,
    ELEVATOR_OPEN
} elevator_state;

// Define the directions an elevator can move
typedef enum {
    ELEVATOR_UP,
    ELEVATOR_DOWN
} elevator_direction;

// Define an elevator
typedef struct {
    int current_floor;
    elevator_state state;
    elevator_direction direction;
    int destination_floor;
    int num_passengers;
} elevator;

// Define the building
typedef struct {
    int num_floors;
    int num_elevators;
    elevator elevators[MAX_ELEVATORS];
} building;

// Initialize the building
void init_building(building *b) {
    b->num_floors = MAX_FLOORS;
    b->num_elevators = MAX_ELEVATORS;
    for (int i = 0; i < b->num_elevators; i++) {
        b->elevators[i].current_floor = 1;
        b->elevators[i].state = ELEVATOR_IDLE;
        b->elevators[i].direction = ELEVATOR_UP;
        b->elevators[i].destination_floor = 1;
        b->elevators[i].num_passengers = 0;
    }
}

// Request an elevator
void request_elevator(building *b, int floor) {
    // Find the closest elevator to the requested floor
    int closest_elevator = -1;
    int min_distance = b->num_floors;
    for (int i = 0; i < b->num_elevators; i++) {
        int distance = abs(b->elevators[i].current_floor - floor);
        if (distance < min_distance) {
            closest_elevator = i;
            min_distance = distance;
        }
    }

    // If the closest elevator is moving in the wrong direction, reverse its direction
    if (b->elevators[closest_elevator].direction == ELEVATOR_UP && floor < b->elevators[closest_elevator].current_floor) {
        b->elevators[closest_elevator].direction = ELEVATOR_DOWN;
    } else if (b->elevators[closest_elevator].direction == ELEVATOR_DOWN && floor > b->elevators[closest_elevator].current_floor) {
        b->elevators[closest_elevator].direction = ELEVATOR_UP;
    }

    // Set the destination floor of the elevator
    b->elevators[closest_elevator].destination_floor = floor;

    // If the elevator is idle, start it moving
    if (b->elevators[closest_elevator].state == ELEVATOR_IDLE) {
        b->elevators[closest_elevator].state = ELEVATOR_MOVING;
    }
}

// Update the elevators
void update_elevators(building *b) {
    for (int i = 0; i < b->num_elevators; i++) {
        // If the elevator is moving, update its position
        if (b->elevators[i].state == ELEVATOR_MOVING) {
            if (b->elevators[i].direction == ELEVATOR_UP) {
                b->elevators[i].current_floor++;
            } else if (b->elevators[i].direction == ELEVATOR_DOWN) {
                b->elevators[i].current_floor--;
            }

            // If the elevator has reached its destination floor, open the doors
            if (b->elevators[i].current_floor == b->elevators[i].destination_floor) {
                b->elevators[i].state = ELEVATOR_OPEN;
            }
        }
    }
}

// Print the status of the building
void print_building(building *b) {
    for (int i = b->num_floors; i >= 1; i--) {
        printf("Floor %d: ", i);
        for (int j = 0; j < b->num_elevators; j++) {
            if (b->elevators[j].current_floor == i) {
                printf("E");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the building
    building b;
    init_building(&b);

    // Run the simulation for a number of steps
    int num_steps = 100;
    for (int i = 0; i < num_steps; i++) {
        // Request a random elevator
        int floor = rand() % b.num_floors + 1;
        request_elevator(&b, floor);

        // Update the elevators
        update_elevators(&b);

        // Print the status of the building
        print_building(&b);
    }

    return 0;
}