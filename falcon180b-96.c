//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 10

// Elevator structure
typedef struct {
    int floor;
    int passengers;
} Elevator;

// Building structure
typedef struct {
    int num_floors;
    Elevator elevators[NUM_ELEVATORS];
} Building;

// Initialize the building with elevators on the ground floor
void init_building(Building* building) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        building->elevators[i].floor = 0;
        building->elevators[i].passengers = 0;
    }
    building->num_floors = NUM_FLOORS;
}

// Move the elevator up or down
void move_elevator(Elevator* elevator, int direction) {
    if (direction == 1) {
        elevator->floor++;
    } else {
        elevator->floor--;
    }
}

// Add a passenger to the elevator
void add_passenger(Elevator* elevator) {
    if (elevator->passengers < MAX_PASSENGERS) {
        elevator->passengers++;
    }
}

// Remove a passenger from the elevator
void remove_passenger(Elevator* elevator) {
    if (elevator->passengers > 0) {
        elevator->passengers--;
    }
}

// Move the elevator and simulate passengers entering and exiting
void simulate_elevator(Elevator* elevator, int floor, int passengers) {
    int i;
    for (i = 0; i < passengers; i++) {
        add_passenger(elevator);
    }
    move_elevator(elevator, 1);
    printf("Elevator %d is moving up to floor %d with %d passengers.\n", elevator->floor, floor, elevator->passengers);
    for (i = 0; i < passengers; i++) {
        remove_passenger(elevator);
    }
    move_elevator(elevator, -1);
    printf("Elevator %d is moving down to ground floor.\n", elevator->floor);
}

// Main function
int main() {
    srand(time(NULL));
    Building building;
    init_building(&building);
    int i;
    for (i = 0; i < NUM_FLOORS; i++) {
        int elevator = rand() % NUM_ELEVATORS;
        int passengers = rand() % MAX_PASSENGERS + 1;
        simulate_elevator(&building.elevators[elevator], i, passengers);
    }
    return 0;
}