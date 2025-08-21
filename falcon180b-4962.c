//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 3

typedef struct {
    int floor;
    int destination;
    int direction;
} Passenger;

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
    int passengers_inside;
} Elevator;

Elevator elevators[MAX_ELEVATORS];
Passenger passengers[MAX_FLOORS];

// Initialize elevator and passenger data
void init() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 0;
        elevators[i].passengers_inside = 0;
    }

    for (int i = 0; i < MAX_FLOORS; i++) {
        passengers[i].floor = i;
        passengers[i].destination = rand() % MAX_FLOORS;
        passengers[i].direction = 0;
    }
}

// Move the elevator up or down
void move_elevator(int elevator_index, int direction) {
    if (direction == 0) {
        elevators[elevator_index].current_floor++;
    } else {
        elevators[elevator_index].current_floor--;
    }
}

// Check if the elevator has reached its destination
int is_destination_reached(int elevator_index) {
    if (elevators[elevator_index].current_floor == elevators[elevator_index].destination_floor) {
        return 1;
    }
    return 0;
}

// Move the passenger to the elevator
void move_passenger(int elevator_index, int passenger_index) {
    if (elevators[elevator_index].direction == 0) {
        elevators[elevator_index].destination_floor = passengers[passenger_index].destination;
    } else {
        elevators[elevator_index].destination_floor = elevators[elevator_index].current_floor + 1;
    }

    elevators[elevator_index].direction = 1;
}

// Main function
int main() {
    srand(time(NULL));
    init();

    while (1) {
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].passengers_inside == 0) {
                for (int j = 0; j < MAX_FLOORS; j++) {
                    if (passengers[j].destination == elevators[i].current_floor) {
                        move_passenger(i, j);
                        elevators[i].passengers_inside++;
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].passengers_inside > 0) {
                move_elevator(i, elevators[i].direction);
            }
        }

        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (is_destination_reached(i)) {
                for (int j = 0; j < MAX_FLOORS; j++) {
                    if (passengers[j].destination == elevators[i].current_floor) {
                        elevators[i].passengers_inside--;
                        elevators[i].destination_floor = 0;
                        elevators[i].direction = 0;
                        break;
                    }
                }
            }
        }
    }

    return 0;
}