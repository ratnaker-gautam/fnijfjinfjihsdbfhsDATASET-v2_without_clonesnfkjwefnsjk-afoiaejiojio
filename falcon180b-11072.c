//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20
#define ELEVATOR_CAPACITY 8
#define ELEVATOR_SPEED 2
#define WAIT_TIME 3
#define MAX_WAIT_TIME 10

typedef struct {
    int floor;
    int direction;
    int speed;
    int waitTime;
} Elevator;

typedef struct {
    int floor;
    int direction;
    int waitTime;
} Passenger;

Elevator createElevator(int floor) {
    Elevator elevator;
    elevator.floor = floor;
    elevator.direction = 1;
    elevator.speed = ELEVATOR_SPEED;
    elevator.waitTime = 0;
    return elevator;
}

Passenger createPassenger(int floor, int direction) {
    Passenger passenger;
    passenger.floor = floor;
    passenger.direction = direction;
    passenger.waitTime = 0;
    return passenger;
}

void moveElevator(Elevator* elevator) {
    elevator->waitTime--;
    if (elevator->waitTime == 0) {
        if (elevator->direction == 1) {
            elevator->floor++;
        } else {
            elevator->floor--;
        }
        elevator->waitTime = WAIT_TIME;
    }
}

void movePassenger(Passenger* passenger, Elevator* elevator) {
    passenger->waitTime--;
    if (passenger->waitTime == 0) {
        if (passenger->direction == 1) {
            if (elevator->floor < passenger->floor) {
                elevator->floor++;
            } else if (elevator->floor > passenger->floor) {
                elevator->floor--;
            } else {
                passenger->floor = elevator->floor;
                printf("Passenger %d has reached floor %d\n", passenger->floor, elevator->floor);
            }
        } else {
            if (elevator->floor > passenger->floor) {
                elevator->floor--;
            } else if (elevator->floor < passenger->floor) {
                elevator->floor++;
            } else {
                passenger->floor = elevator->floor;
                printf("Passenger %d has reached floor %d\n", passenger->floor, elevator->floor);
            }
        }
        passenger->waitTime = WAIT_TIME;
    }
}

int main() {
    srand(time(NULL));
    Elevator elevator = createElevator(0);
    Passenger passengers[NUM_PASSENGERS];
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        int floor = rand() % NUM_FLOORS;
        int direction = rand() % 2;
        passengers[i] = createPassenger(floor, direction);
    }

    int numPassengers = 0;
    while (numPassengers < NUM_PASSENGERS) {
        for (int i = 0; i < NUM_PASSENGERS; i++) {
            if (passengers[i].waitTime == 0) {
                movePassenger(&passengers[i], &elevator);
            }
        }
        moveElevator(&elevator);
    }

    return 0;
}