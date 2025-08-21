//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10
#define MAX_DESTINATIONS 100

typedef struct {
    int floor;
    int destination;
    int waitingTime;
} Passenger;

typedef struct {
    int currentFloor;
    int targetFloor;
    int currentPassengers;
    Passenger passengers[MAX_PASSENGERS];
} Elevator;

void initializePassenger(Passenger* passenger) {
    passenger->floor = rand() % MAX_FLOORS;
    passenger->destination = rand() % MAX_FLOORS;
    passenger->waitingTime = 0;
}

void initializeElevator(Elevator* elevator) {
    elevator->currentFloor = rand() % MAX_FLOORS;
    elevator->targetFloor = rand() % MAX_FLOORS;
    elevator->currentPassengers = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        initializePassenger(&elevator->passengers[i]);
    }
}

void printPassenger(Passenger passenger) {
    printf("Passenger %d is on floor %d and wants to go to floor %d.\n", passenger.destination, passenger.floor, passenger.destination);
}

void printElevator(Elevator elevator) {
    printf("Elevator is on floor %d and has %d passengers.\n", elevator.currentFloor, elevator.currentPassengers);
    for (int i = 0; i < elevator.currentPassengers; i++) {
        printPassenger(elevator.passengers[i]);
    }
}

int main() {
    Elevator elevator;
    initializeElevator(&elevator);
    int numPassengers = rand() % MAX_PASSENGERS;
    for (int i = 0; i < numPassengers; i++) {
        Passenger passenger;
        initializePassenger(&passenger);
        elevator.passengers[i] = passenger;
        elevator.currentPassengers++;
    }

    int numFloors = rand() % MAX_FLOORS;
    for (int i = 0; i < numFloors; i++) {
        elevator.currentFloor = elevator.targetFloor = rand() % MAX_FLOORS;
        printf("Elevator is on floor %d.\n", elevator.currentFloor);
        for (int j = 0; j < elevator.currentPassengers; j++) {
            if (elevator.passengers[j].destination == elevator.currentFloor) {
                printf("Passenger %d has reached their destination.\n", elevator.passengers[j].destination);
                elevator.currentPassengers--;
                break;
            }
        }
    }

    return 0;
}