//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

struct Elevator {
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
    int passengers;
};

struct Floor {
    int num_passengers_waiting_up;
    int num_passengers_waiting_down;
};

struct Building {
    struct Elevator elevators[NUM_ELEVATORS];
    struct Floor floors[NUM_FLOORS];
};

struct Passenger {
    int start_floor;
    int destination_floor;
    int time_entered;
};

void initialize_building(struct Building *building) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        building->elevators[i].current_floor = 1;
        building->elevators[i].destination_floor = 1;
        building->elevators[i].direction = 1;
        building->elevators[i].passengers = 0;
    }

    for (int i = 0; i < NUM_FLOORS; i++) {
        building->floors[i].num_passengers_waiting_up = 0;
        building->floors[i].num_passengers_waiting_down = 0;
    }
}

void print_building(struct Building *building) {
    printf("Building:\n");
    for (int i = NUM_FLOORS - 1; i >= 0; i--) {
        printf("Floor %d: %d passengers waiting up, %d passengers waiting down\n", i + 1, building->floors[i].num_passengers_waiting_up, building->floors[i].num_passengers_waiting_down);
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        printf("Elevator %d: current floor %d, destination floor %d, %d passengers\n", i + 1, building->elevators[i].current_floor, building->elevators[i].destination_floor, building->elevators[i].passengers);
    }
}

void move_elevators(struct Building *building) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        struct Elevator *elevator = &building->elevators[i];

        // If the elevator is at its destination floor, open the doors and let passengers off
        if (elevator->current_floor == elevator->destination_floor) {
            elevator->passengers = 0; // TODO: actually let passengers off
        }

        // If the elevator is not at its destination floor, move it one floor in the specified direction
        else {
            elevator->current_floor += elevator->direction;
        }
    }
}

void generate_passengers(struct Building *building) {
    // TODO: actually generate passengers
}

int main() {
    struct Building building;
    initialize_building(&building);

    while (1) {
        // Print the building
        print_building(&building);

        // Move the elevators
        move_elevators(&building);

        // Generate passengers
        generate_passengers(&building);

        // Sleep for a bit
        usleep(100000); // 100 milliseconds
    }

    return 0;
}