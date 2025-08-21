//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Elevator Simulation

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int current_floor;
    int destination_floor;
    int passengers[MAX_PASSENGERS];
} elevator_t;

int main() {
    srand(time(NULL));

    elevator_t elevator;
    elevator.current_floor = 1;
    elevator.destination_floor = 1;

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        elevator.passengers[i] = 0;
    }

    while (1) {
        int direction = rand() % 2; // 0 = down, 1 = up
        int floor = rand() % MAX_FLOORS + 1;

        if (direction == 0) {
            elevator.destination_floor = floor;
        } else {
            elevator.destination_floor = floor;
        }

        printf("The elevator is moving to floor %d\n", elevator.destination_floor);

        if (elevator.current_floor != elevator.destination_floor) {
            if (direction == 0) {
                elevator.current_floor--;
            } else {
                elevator.current_floor++;
            }
        } else {
            printf("The elevator has arrived at floor %d\n", elevator.current_floor);
        }

        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (elevator.passengers[i] == elevator.current_floor) {
                printf("Passenger %d is getting off at floor %d\n", i + 1, elevator.current_floor);
                elevator.passengers[i] = 0;
            }
        }

        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (elevator.passengers[i] == 0 && rand() % 2) {
                printf("Passenger %d is getting on at floor %d\n", i + 1, elevator.current_floor);
                elevator.passengers[i] = elevator.current_floor;
            }
        }

        printf("The elevator is now at floor %d\n", elevator.current_floor);
    }

    return 0;
}