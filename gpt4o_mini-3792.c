//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    char title[NAME_LENGTH];
    int currentFloor;
    int destinationFloor;
} Passenger;

typedef struct {
    Passenger passengers[MAX_PASSENGERS];
    int passengerCount;
    int currentFloor;
} Elevator;

void initializeElevator(Elevator *elevator) {
    elevator->passengerCount = 0;
    elevator->currentFloor = 0; // Ground floor
}

void addPassenger(Elevator *elevator, char *name, char *title, int destinationFloor) {
    if (elevator->passengerCount < MAX_PASSENGERS) {
        strcpy(elevator->passengers[elevator->passengerCount].name, name);
        strcpy(elevator->passengers[elevator->passengerCount].title, title);
        elevator->passengers[elevator->passengerCount].currentFloor = elevator->currentFloor;
        elevator->passengers[elevator->passengerCount].destinationFloor = destinationFloor;
        elevator->passengerCount++;
        printf("%s, the %s, embarks on the journey to floor %d.\n", name, title, destinationFloor);
    } else {
        printf("Alas! The elevator is full. %s, the %s, must wait for the next ride.\n", name, title);
    }
}

void removePassenger(Elevator *elevator, int index) {
    printf("%s, the %s, has departed from the elevator on floor %d.\n",
           elevator->passengers[index].name,
           elevator->passengers[index].title,
           elevator->passengers[index].destinationFloor);
    
    for (int i = index; i < elevator->passengerCount - 1; i++) {
        elevator->passengers[i] = elevator->passengers[i + 1];
    }
    elevator->passengerCount--;
}

void moveToFloor(Elevator *elevator, int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("There is no such floor in this castle, noble one!\n");
        return;
    }
    printf("\nThe elevator ascends to floor %d...\n", floor);
    elevator->currentFloor = floor;

    for (int i = 0; i < elevator->passengerCount; i++) {
        if (elevator->passengers[i].destinationFloor == elevator->currentFloor) {
            removePassenger(elevator, i);
            i--; // Adjust index due to removal
        }
    }

    printf("The elevator hath reached floor %d. The remaining passengers are:\n", elevator->currentFloor);
    for (int i = 0; i < elevator->passengerCount; i++) {
        printf("%s, the %s, awaits a new journey.\n", elevator->passengers[i].name, elevator->passengers[i].title);
    }
}

int main() {
    Elevator castleElevator;
    initializeElevator(&castleElevator);

    addPassenger(&castleElevator, "Sir Lancelot", "Knight", 3);
    addPassenger(&castleElevator, "Lady Guinevere", "Noblewoman", 2);
    addPassenger(&castleElevator, "Peasant John", "Peasant", 1);
    addPassenger(&castleElevator, "Merlin", "Wizard", 5);
    addPassenger(&castleElevator, "Dame Arwen", "Dame", 4);
    addPassenger(&castleElevator, "Jester Bob", "Jester", 6); // This one should fail

    moveToFloor(&castleElevator, 2);
    moveToFloor(&castleElevator, 3);
    moveToFloor(&castleElevator, 5);
    moveToFloor(&castleElevator, 0); // Trying to go down

    printf("The elevator journey is complete. May the grace of the king be with you!\n");
    return 0;
}