//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int currentFloor;
    int passengers;
} Elevator;

typedef struct {
    int floorRequests[MAX_FLOORS];
} Building;

void initializeBuilding(Building *building) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        building->floorRequests[i] = 0;
    }
}

void initializeElevator(Elevator *elevator) {
    elevator->currentFloor = 0;
    elevator->passengers = 0;
}

void requestFloor(Building *building, int floor) {
    if (floor >= 0 && floor < MAX_FLOORS) {
        building->floorRequests[floor]++;
    } else {
        printf("Invalid floor request: %d\n", floor);
    }
}

void displayStatus(Elevator *elevator, Building *building) {
    printf("Elevator is on floor %d with %d passengers\n", elevator->currentFloor, elevator->passengers);
    printf("Floor requests: ");
    for (int i = 0; i < MAX_FLOORS; i++) {
        printf("%d(%d) ", i, building->floorRequests[i]);
    }
    printf("\n");
}

bool loadPassengers(Elevator *elevator) {
    if (elevator->passengers < MAX_CAPACITY) {
        printf("Loading passengers...\n");
        elevator->passengers++;
        return true;
    }
    printf("Elevator is at full capacity!\n");
    return false;
}

void unloadPassengers(Elevator *elevator) {
    if (elevator->passengers > 0) {
        printf("Unloading passengers...\n");
        elevator->passengers--;
    } else {
        printf("No passengers to unload!\n");
    }
}

void moveElevator(Elevator *elevator, int targetFloor) {
    if (targetFloor != elevator->currentFloor) {
        printf("Moving elevator from floor %d to floor %d\n", elevator->currentFloor, targetFloor);
        elevator->currentFloor = targetFloor;
        sleep(1); // Simulate time taken to move
    }
}

void serveRequests(Elevator *elevator, Building *building) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        while (building->floorRequests[i] > 0) {
            moveElevator(elevator, i);
            unloadPassengers(elevator);
            loadPassengers(elevator);
            building->floorRequests[i]--;
        }
    }
}

int main() {
    Building building;
    Elevator elevator;

    initializeBuilding(&building);
    initializeElevator(&elevator);

    printf("Welcome to the Elevator Simulation!\n");

    while (1) {
        displayStatus(&elevator, &building);
        printf("Enter the floor request (0 - %d) or -1 to exit: ", MAX_FLOORS - 1);
        int floorRequest;
        scanf("%d", &floorRequest);

        if (floorRequest == -1) {
            printf("Exiting simulation...\n");
            break;
        }

        requestFloor(&building, floorRequest);
        serveRequests(&elevator, &building);
    }

    return 0;
}