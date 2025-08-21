//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define FLOORS 10
#define CAPACITY 5

// Elevator states
typedef enum {
    IDLE,
    UP,
    DOWN
} ElevatorState;

// Elevator structure
typedef struct {
    int floor;
    ElevatorState state;
    int passengers[CAPACITY];
    int num_passengers;
} Elevator;

// Building structure
typedef struct {
    int floors[FLOORS];
    Elevator elevator;
} Building;

// Initialize the building
void init_building(Building *building) {
    for (int i = 0; i < FLOORS; i++) {
        building->floors[i] = 0;
    }

    building->elevator.floor = 0;
    building->elevator.state = IDLE;
    building->elevator.num_passengers = 0;
}

// Request the elevator from a floor
void request_elevator(Building *building, int floor) {
    building->floors[floor] = 1;
}

// Step the elevator
void step_elevator(Building *building) {
    // Check if the elevator is idle
    if (building->elevator.state == IDLE) {
        // Find the nearest floor with a request
        int nearest_floor = -1;
        for (int i = 0; i < FLOORS; i++) {
            if (building->floors[i] == 1) {
                if (nearest_floor == -1 || abs(i - building->elevator.floor) < abs(nearest_floor - building->elevator.floor)) {
                    nearest_floor = i;
                }
            }
        }

        // If there is a request, move the elevator to that floor
        if (nearest_floor != -1) {
            if (nearest_floor > building->elevator.floor) {
                building->elevator.state = UP;
            } else if (nearest_floor < building->elevator.floor) {
                building->elevator.state = DOWN;
            }
        }
    }

    // Move the elevator
    if (building->elevator.state == UP) {
        building->elevator.floor++;
    } else if (building->elevator.state == DOWN) {
        building->elevator.floor--;
    }

    // Check if the elevator has reached a floor with a request
    if (building->floors[building->elevator.floor] == 1) {
        // Let the passengers off the elevator
        for (int i = 0; i < building->elevator.num_passengers; i++) {
            if (building->elevator.passengers[i] == building->elevator.floor) {
                building->elevator.passengers[i] = -1;
                building->elevator.num_passengers--;
            }
        }

        // Pick up passengers from the floor
        for (int i = 0; i < CAPACITY && building->elevator.num_passengers < CAPACITY; i++) {
            if (building->floors[building->elevator.floor] == 1) {
                building->elevator.passengers[building->elevator.num_passengers] = building->elevator.floor;
                building->elevator.num_passengers++;
                building->floors[building->elevator.floor] = 0;
            }
        }
    }

    // Check if the elevator has reached the top or bottom floor
    if (building->elevator.floor == FLOORS - 1) {
        building->elevator.state = DOWN;
    } else if (building->elevator.floor == 0) {
        building->elevator.state = UP;
    }
}

// Print the building
void print_building(Building *building) {
    for (int i = FLOORS - 1; i >= 0; i--) {
        printf("%d: ", i);
        for (int j = 0; j < CAPACITY; j++) {
            if (building->elevator.passengers[j] == i) {
                printf("O");
            } else {
                printf(".");
            }
        }
        if (building->elevator.floor == i) {
            printf(" E");
        } else {
            printf(" ");
        }
        if (building->floors[i] == 1) {
            printf(" *");
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the building
    Building building;
    init_building(&building);

    // Request the elevator from the 5th floor
    request_elevator(&building, 5);

    // Step the elevator
    for (int i = 0; i < 10; i++) {
        step_elevator(&building);

        // Print the building
        print_building(&building);
    }

    return 0;
}