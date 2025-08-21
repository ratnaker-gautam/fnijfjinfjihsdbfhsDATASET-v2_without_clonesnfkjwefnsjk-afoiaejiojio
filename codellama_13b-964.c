//Code Llama-13B DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
/*
 * Elevator Simulation Program
 *
 * By Linus Torvalds
 *
 * This program simulates an elevator moving between floors.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 10

typedef struct {
    int current_floor;
    int destination_floor;
    int passengers[MAX_PASSENGERS];
    int num_passengers;
} elevator_t;

elevator_t elevators[MAX_FLOORS];

void move_elevator(elevator_t *elevator) {
    if (elevator->destination_floor == elevator->current_floor) {
        return;
    }

    if (elevator->destination_floor > elevator->current_floor) {
        elevator->current_floor++;
    } else {
        elevator->current_floor--;
    }

    printf("Elevator on floor %d moving to floor %d\n", elevator->current_floor, elevator->destination_floor);
}

void add_passenger(elevator_t *elevator, int passenger) {
    if (elevator->num_passengers >= MAX_PASSENGERS) {
        return;
    }

    elevator->passengers[elevator->num_passengers] = passenger;
    elevator->num_passengers++;

    printf("Added passenger %d to elevator on floor %d\n", passenger, elevator->current_floor);
}

void remove_passenger(elevator_t *elevator, int passenger) {
    if (elevator->num_passengers == 0) {
        return;
    }

    int i;
    for (i = 0; i < elevator->num_passengers; i++) {
        if (elevator->passengers[i] == passenger) {
            elevator->passengers[i] = elevator->passengers[elevator->num_passengers - 1];
            elevator->num_passengers--;
            break;
        }
    }

    printf("Removed passenger %d from elevator on floor %d\n", passenger, elevator->current_floor);
}

int main() {
    int i;

    for (i = 0; i < MAX_FLOORS; i++) {
        elevators[i].current_floor = i;
        elevators[i].destination_floor = i;
        elevators[i].num_passengers = 0;
    }

    while (1) {
        int floor;
        int action;
        int passenger;

        printf("Enter floor: ");
        scanf("%d", &floor);

        printf("Enter action (1 for add, 2 for remove): ");
        scanf("%d", &action);

        if (action == 1) {
            printf("Enter passenger: ");
            scanf("%d", &passenger);
            add_passenger(&elevators[floor], passenger);
        } else if (action == 2) {
            printf("Enter passenger: ");
            scanf("%d", &passenger);
            remove_passenger(&elevators[floor], passenger);
        }

        move_elevator(&elevators[floor]);
    }

    return 0;
}