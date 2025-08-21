//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20

typedef struct {
    int id;
    int destination;
    int current_floor;
} Passenger;

typedef struct {
    int num_passengers;
    int current_floor;
    int direction;
    Passenger passengers[MAX_PASSENGERS];
} Elevator;

void initialize_elevator(Elevator* elevator, int num_passengers) {
    elevator->num_passengers = num_passengers;
    elevator->current_floor = 0;
    elevator->direction = 1;
    for (int i = 0; i < num_passengers; i++) {
        elevator->passengers[i].id = i;
        elevator->passengers[i].destination = rand() % MAX_FLOORS;
        elevator->passengers[i].current_floor = 0;
    }
}

void move_elevator(Elevator* elevator) {
    if (elevator->current_floor == elevator->passengers[0].destination) {
        elevator->direction = -1;
    } else if (elevator->current_floor == MAX_FLOORS - 1) {
        elevator->direction = 1;
    }
    elevator->current_floor += elevator->direction;
    for (int i = 0; i < elevator->num_passengers; i++) {
        if (elevator->passengers[i].destination == elevator->current_floor) {
            elevator->passengers[i].current_floor = elevator->current_floor;
        }
    }
}

void print_elevator(Elevator* elevator) {
    printf("Elevator %d is on floor %d and moving %s\n", elevator->passengers[0].id, elevator->current_floor, elevator->direction == 1? "up" : "down");
}

void print_passengers(Elevator* elevator) {
    for (int i = 0; i < elevator->num_passengers; i++) {
        printf("Passenger %d is on floor %d and going to floor %d\n", elevator->passengers[i].id, elevator->passengers[i].current_floor, elevator->passengers[i].destination);
    }
}

int main() {
    srand(time(NULL));
    Elevator elevator;
    initialize_elevator(&elevator, 5);
    while (1) {
        move_elevator(&elevator);
        print_elevator(&elevator);
        print_passengers(&elevator);
        printf("\n");
        if (elevator.current_floor == MAX_FLOORS - 1) {
            break;
        }
    }
    return 0;
}