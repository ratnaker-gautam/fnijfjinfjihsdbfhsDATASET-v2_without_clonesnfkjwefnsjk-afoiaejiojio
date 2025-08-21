//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSENGERS 10
#define MAX_FLOORS 5

typedef struct {
    char name[20];
    int floor;
    int destination;
} Passenger;

typedef struct {
    Passenger passengers[MAX_PASSENGERS];
    int numPassengers;
    int currentFloor;
    int elevatorStatus;
} Elevator;

void initElevator(Elevator* e) {
    e->numPassengers = 0;
    e->currentFloor = 0;
    e->elevatorStatus = 0;
}

void addPassenger(Elevator* e, char* name, int floor, int destination) {
    if (e->numPassengers < MAX_PASSENGERS) {
        strcpy(e->passengers[e->numPassengers].name, name);
        e->passengers[e->numPassengers].floor = floor;
        e->passengers[e->numPassengers].destination = destination;
        e->numPassengers++;
    } else {
        printf("Elevator is full, no more passengers can be added.\n");
    }
}

void removePassenger(Elevator* e, char* name) {
    for (int i = 0; i < e->numPassengers; i++) {
        if (strcmp(e->passengers[i].name, name) == 0) {
            e->passengers[i].name[0] = '\0';
            e->numPassengers--;
            break;
        }
    }
}

void displayPassengers(Elevator* e) {
    printf("Current Floor: %d\n", e->currentFloor);
    printf("Number of Passengers: %d\n", e->numPassengers);
    printf("Passengers: ");
    for (int i = 0; i < e->numPassengers; i++) {
        printf("%s (%d, %d)\n", e->passengers[i].name, e->passengers[i].floor, e->passengers[i].destination);
    }
}

void moveElevator(Elevator* e) {
    if (e->elevatorStatus == 0) {
        e->elevatorStatus = 1;
        printf("Elevator is moving to floor %d.\n", e->currentFloor);
        e->currentFloor++;
    } else if (e->elevatorStatus == 1) {
        e->elevatorStatus = 2;
        printf("Elevator is opening doors on floor %d.\n", e->currentFloor);
        if (e->currentFloor < e->passengers[0].floor) {
            printf("Elevator is moving down to floor %d.\n", e->passengers[0].floor);
            e->currentFloor--;
        } else {
            printf("Elevator is moving up to floor %d.\n", e->passengers[0].floor);
            e->currentFloor++;
        }
    } else if (e->elevatorStatus == 2) {
        e->elevatorStatus = 3;
        printf("Elevator is closing doors on floor %d.\n", e->currentFloor);
        printf("Elevator is moving to floor %d.\n", e->passengers[0].floor);
        e->currentFloor = e->passengers[0].floor;
        e->elevatorStatus = 1;
    } else if (e->elevatorStatus == 3) {
        e->elevatorStatus = 0;
        printf("Elevator has reached floor %d.\n", e->passengers[0].floor);
    }
}

int main() {
    Elevator e;
    initElevator(&e);

    char* names[5] = {"John", "Jane", "Alice", "Bob", "Mary"};
    int floors[5] = {0, 2, 3, 1, 4};
    int destinations[5] = {2, 3, 0, 3, 4};

    for (int i = 0; i < 5; i++) {
        addPassenger(&e, names[i], floors[i], destinations[i]);
    }

    displayPassengers(&e);

    moveElevator(&e);

    displayPassengers(&e);

    removePassenger(&e, "Bob");

    displayPassengers(&e);

    return 0;
}