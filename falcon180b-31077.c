//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10

typedef struct {
    int destination;
    int current_floor;
} passenger;

int elevator_current_floor = 0;
int elevator_direction = 0;

passenger passengers[MAX_PASSENGERS];

void initialize_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].destination = rand() % MAX_FLOORS + 1;
        passengers[i].current_floor = 0;
    }
}

void print_passengers() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d: Destination floor %d, current floor %d\n", i+1, passengers[i].destination, passengers[i].current_floor);
    }
}

void move_elevator() {
    if (elevator_direction == 0) {
        elevator_current_floor++;
        if (elevator_current_floor > passengers[0].destination) {
            elevator_current_floor = passengers[0].destination;
        }
    } else {
        elevator_current_floor--;
        if (elevator_current_floor < passengers[0].destination) {
            elevator_current_floor = passengers[0].destination;
        }
    }
}

void elevator_algorithm() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].current_floor == elevator_current_floor) {
            if (elevator_direction == 0) {
                if (passengers[i].destination > elevator_current_floor) {
                    elevator_current_floor++;
                } else {
                    passengers[i].current_floor = passengers[i].destination;
                }
            } else {
                if (passengers[i].destination < elevator_current_floor) {
                    elevator_current_floor--;
                } else {
                    passengers[i].current_floor = passengers[i].destination;
                }
            }
        }
    }
}

int main() {
    int i;
    initialize_passengers();
    printf("Initial state:\n");
    print_passengers();
    while (1) {
        move_elevator();
        elevator_algorithm();
        printf("\nCurrent state:\n");
        print_passengers();
        if (all_passengers_reached_destinations()) {
            break;
        }
    }
    return 0;
}

int all_passengers_reached_destinations() {
    int i;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].current_floor!= passengers[i].destination) {
            return 0;
        }
    }
    return 1;
}