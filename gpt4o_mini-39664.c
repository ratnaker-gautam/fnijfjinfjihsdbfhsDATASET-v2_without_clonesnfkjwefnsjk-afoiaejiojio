//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FLOORS 50
#define MAX_CAPACITY 5

typedef struct {
    int currentFloor;
    int destinationFloor;
    int id;
    char name[30];
} Passenger;

typedef struct {
    Passenger passengers[MAX_CAPACITY];
    int currentCapacity;
    int currentFloor;
    int direction; // 1 for up, -1 for down, 0 for stopped
} Elevator;

void initElevator(Elevator *elevator) {
    elevator->currentFloor = 1;
    elevator->currentCapacity = 0;
    elevator->direction = 0;
    memset(elevator->passengers, 0, sizeof(elevator->passengers));
}

void addPassenger(Elevator *elevator, Passenger p) {
    if (elevator->currentCapacity < MAX_CAPACITY) {
        elevator->passengers[elevator->currentCapacity++] = p;
        printf("Passenger %s (ID: %d) added to the elevator\n", p.name, p.id);
    } else {
        printf("Elevator is at full capacity! Passenger %s cannot enter.\n", p.name);
    }
}

void removePassenger(Elevator *elevator, int id) {
    for (int i = 0; i < elevator->currentCapacity; i++) {
        if (elevator->passengers[i].id == id) {
            printf("Passenger %s (ID: %d) has exited at floor %d.\n", elevator->passengers[i].name, elevator->passengers[i].id, elevator->currentFloor);
            for (int j = i; j < elevator->currentCapacity - 1; j++) {
                elevator->passengers[j] = elevator->passengers[j + 1];
            }
            elevator->currentCapacity--;
            return;
        }
    }
    printf("Passenger with ID %d not found in the elevator.\n", id);
}

void moveElevator(Elevator *elevator) {
    if (elevator->currentCapacity == 0) {
        elevator->direction = 0;
        printf("Elevator is stopped at floor %d with no passengers.\n", elevator->currentFloor);
        return;
    }

    int highestDestination = 1;
    int lowestDestination = MAX_FLOORS;

    for (int i = 0; i < elevator->currentCapacity; i++) {
        if (elevator->passengers[i].destinationFloor > highestDestination) {
            highestDestination = elevator->passengers[i].destinationFloor;
        }
        if (elevator->passengers[i].destinationFloor < lowestDestination) {
            lowestDestination = elevator->passengers[i].destinationFloor;
        }
    }

    if (elevator->currentFloor < lowestDestination) {
        elevator->direction = 1; // up
        elevator->currentFloor++;
    } else if (elevator->currentFloor > highestDestination) {
        elevator->direction = -1; // down
        elevator->currentFloor--;
    } else {
        elevator->direction = 0; // stopped
    }

    printf("Elevator moving %s to floor %d...\n", elevator->direction > 0 ? "up" : (elevator->direction < 0 ? "down" : "stopped"), elevator->currentFloor);

    for (int i = 0; i < elevator->currentCapacity; i++) {
        if (elevator->passengers[i].destinationFloor == elevator->currentFloor) {
            removePassenger(elevator, elevator->passengers[i].id);
        }
    }

    sleep(1); // Simulate elevator travel time
}

int main() {
    Elevator elevator;
    initElevator(&elevator);

    // Sample passengers
    Passenger p1 = {1, 5, 101, "Zyra"};
    Passenger p2 = {1, 3, 102, "Cyborg"};
    Passenger p3 = {1, 10, 103, "Digit"};
    Passenger p4 = {1, 2, 104, "Netrunner"};
    Passenger p5 = {1, 7, 105, "Blade"};
    Passenger p6 = {1, 12, 106, "Ghost"};

    addPassenger(&elevator, p1);
    addPassenger(&elevator, p2);
    addPassenger(&elevator, p3);
    addPassenger(&elevator, p4);
    addPassenger(&elevator, p5);
    addPassenger(&elevator, p6); // This one should not fit

    // Simulate elevator operation
    while (elevator.currentCapacity > 0) {
        moveElevator(&elevator);
    }

    printf("All passengers have exited. Elevator shutting down...\n");
    return 0;
}