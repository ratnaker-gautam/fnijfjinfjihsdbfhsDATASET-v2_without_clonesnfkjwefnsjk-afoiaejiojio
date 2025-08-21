//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING_UP 1
#define ELEVATOR_MOVING_DOWN 2
#define ELEVATOR_DOOR_OPEN 3

// Passenger states
#define PASSENGER_WAITING 0
#define PASSENGER_IN_ELEVATOR 1

// Building parameters
#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

// Elevator data structure
typedef struct {
    int state;
    int current_floor;
    int destination_floor;
    int num_passengers;
} Elevator;

// Passenger data structure
typedef struct {
    int state;
    int current_floor;
    int destination_floor;
} Passenger;

// Building data structure
typedef struct {
    Elevator elevators[NUM_ELEVATORS];
    Passenger passengers[NUM_FLOORS];
} Building;

// Function to initialize the building
void init_building(Building *building) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        building->elevators[i].state = ELEVATOR_IDLE;
        building->elevators[i].current_floor = 1;
        building->elevators[i].destination_floor = 1;
        building->elevators[i].num_passengers = 0;
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        building->passengers[i].state = PASSENGER_WAITING;
        building->passengers[i].current_floor = i + 1;
        building->passengers[i].destination_floor = -1;
    }
}

// Function to print the building status
void print_building(Building *building) {
    printf("\n\n");
    printf("Floor:\t");
    for (int i = 0; i < NUM_FLOORS; i++) {
        printf(" %d", i + 1);
    }
    printf("\n");

    printf("Passengers:");
    for (int i = 0; i < NUM_FLOORS; i++) {
        if (building->passengers[i].state == PASSENGER_WAITING) {
            printf(" [.]");
        } else if (building->passengers[i].state == PASSENGER_IN_ELEVATOR) {
            printf(" [X]");
        } else {
            printf(" [ ]");
        }
    }
    printf("\n");

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d:\t", i + 1);

        switch (building->elevators[i].state) {
            case ELEVATOR_IDLE:
                printf("IDLE");
                break;
            case ELEVATOR_MOVING_UP:
                printf("UP");
                break;
            case ELEVATOR_MOVING_DOWN:
                printf("DOWN");
                break;
            case ELEVATOR_DOOR_OPEN:
                printf("DOOR OPEN");
                break;
        }

        printf(" (Floor %d)\n", building->elevators[i].current_floor);
    }
}

// Function to update the elevator states
void update_elevators(Building *building) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        Elevator *elevator = &building->elevators[i];

        switch (elevator->state) {
            case ELEVATOR_IDLE:
                // Check if there are any passengers waiting
                for (int j = 0; j < NUM_FLOORS; j++) {
                    Passenger *passenger = &building->passengers[j];

                    if (passenger->state == PASSENGER_WAITING && passenger->destination_floor != -1) {
                        // Request elevator
                        elevator->destination_floor = passenger->destination_floor;
                        elevator->state = ELEVATOR_MOVING_UP;
                        break;
                    }
                }
                break;

            case ELEVATOR_MOVING_UP:
                // Move up one floor
                elevator->current_floor++;

                // Check if we have reached the destination floor
                if (elevator->current_floor == elevator->destination_floor) {
                    elevator->state = ELEVATOR_DOOR_OPEN;
                }
                break;

            case ELEVATOR_MOVING_DOWN:
                // Move down one floor
                elevator->current_floor--;

                // Check if we have reached the destination floor
                if (elevator->current_floor == elevator->destination_floor) {
                    elevator->state = ELEVATOR_DOOR_OPEN;
                }
                break;

            case ELEVATOR_DOOR_OPEN:
                // Let passengers in and out
                for (int j = 0; j < NUM_FLOORS; j++) {
                    Passenger *passenger = &building->passengers[j];

                    if (passenger->state == PASSENGER_WAITING && passenger->current_floor == elevator->current_floor) {
                        // Passenger enters elevator
                        passenger->state = PASSENGER_IN_ELEVATOR;
                        passenger->destination_floor = -1;
                        elevator->num_passengers++;
                    } else if (passenger->state == PASSENGER_IN_ELEVATOR && passenger->destination_floor == elevator->current_floor) {
                        // Passenger exits elevator
                        passenger->state = PASSENGER_WAITING;
                        passenger->destination_floor = -1;
                        elevator->num_passengers--;
                    }
                }

                // Close the door and move on
                elevator->state = ELEVATOR_IDLE;
                break;
        }
    }
}

// Function to update the passenger states
void update_passengers(Building *building) {
    for (int i = 0; i < NUM_FLOORS; i++) {
        Passenger *passenger = &building->passengers[i];

        if (passenger->state == PASSENGER_WAITING) {
            // Check if the elevator is on the same floor
            for (int j = 0; j < NUM_ELEVATORS; j++) {
                Elevator *elevator = &building->elevators[j];

                if (elevator->state == ELEVATOR_IDLE && elevator->current_floor == passenger->current_floor) {
                    // Request elevator
                    passenger->destination_floor = -1;
                    elevator->destination_floor = passenger->current_floor;
                    elevator->state = ELEVATOR_MOVING_UP;
                    break;
                }
            }
        }
    }
}

// Main function
int main() {
    // Initialize the building
    Building building;
    init_building(&building);

    // Print the initial building status
    print_building(&building);

    // Run the simulation for 100 steps
    for (int i = 0; i < 100; i++) {
        // Update the elevator states
        update_elevators(&building);

        // Update the passenger states
        update_passengers(&building);

        // Print the building status
        print_building(&building);
    }

    return 0;
}