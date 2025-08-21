//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int direction;
    int speed;
} Elevator;

typedef struct {
    int floor;
    int direction;
} Passenger;

Elevator elevator;
Passenger passengers[10];

void elevator_move() {
    elevator.direction = elevator.direction == 1? -1 : 1;
    elevator.floor += elevator.speed;
    if (elevator.floor > 99) {
        elevator.floor = 99;
    }
    if (elevator.floor < 0) {
        elevator.floor = 0;
    }
    printf("Elevator moved to floor %d\n", elevator.floor);
}

void elevator_stop() {
    elevator.direction = 0;
    elevator.speed = 0;
    printf("Elevator stopped\n");
}

void passenger_board(int floor) {
    elevator.speed = 0;
    elevator.direction = 0;
    printf("Passenger boarded on floor %d\n", floor);
}

void passenger_alight(int floor) {
    elevator.speed = 0;
    elevator.direction = 0;
    printf("Passenger alighted on floor %d\n", floor);
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    for (int i = 0; i < n; i++) {
        passengers[i].floor = rand() % 100;
        passengers[i].direction = rand() % 2;
    }
    elevator.floor = 0;
    elevator.speed = 1;
    elevator.direction = 1;
    printf("Elevator started at floor %d\n", elevator.floor);

    for (int i = 0; i < n; i++) {
        if (passengers[i].floor == elevator.floor) {
            passenger_board(passengers[i].floor);
        } else {
            if (passengers[i].direction == 0) {
                elevator_move();
            } else {
                elevator_stop();
            }
        }
        elevator_move();
    }

    for (int i = 0; i < n; i++) {
        passenger_alight(passengers[i].floor);
    }

    elevator_stop();
    printf("Elevator stopped at floor %d\n", elevator.floor);

    return 0;
}