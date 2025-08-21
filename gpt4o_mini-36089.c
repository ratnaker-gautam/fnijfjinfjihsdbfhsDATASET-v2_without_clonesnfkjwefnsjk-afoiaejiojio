//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    char *name;
    int currentFloor;
} Passenger;

typedef struct {
    int currentFloor;
    Passenger *passengers[MAX_PASSENGERS];
    int numberOfPassengers;
} Elevator;

void initElevator(Elevator *elevator) {
    elevator->currentFloor = 1;
    elevator->numberOfPassengers = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        elevator->passengers[i] = NULL;
    }
}

void enterElevator(Elevator *elevator, Passenger *passenger) {
    if (elevator->numberOfPassengers < MAX_PASSENGERS) {
        elevator->passengers[elevator->numberOfPassengers++] = passenger;
        printf("%s enters the elevator, with dreams so bright!\n", passenger->name);
    } else {
        printf("The elevator is full, alas!\n");
    }
}

void exitElevator(Elevator *elevator, Passenger *passenger) {
    for (int i = 0; i < elevator->numberOfPassengers; i++) {
        if (elevator->passengers[i] == passenger) {
            printf("%s exits the elevator on floor %d, apart from a love so blight.\n",
                   passenger->name, elevator->currentFloor);
            for (int j = i; j < elevator->numberOfPassengers - 1; j++) {
                elevator->passengers[j] = elevator->passengers[j + 1];
            }
            elevator->passengers[--elevator->numberOfPassengers] = NULL;
            return;
        }
    }
    printf("%s is not in the elevator!\n", passenger->name);
}

void moveElevator(Elevator *elevator, int targetFloor) {
    if (targetFloor < 1 || targetFloor > MAX_FLOORS) {
        printf("A place forbidden, beyond the walls we fear!\n");
        return;
    }
    printf("The elevator rises from floor %d to %d!\n", elevator->currentFloor, targetFloor);
    elevator->currentFloor = targetFloor;
    sleep(1); // Simulates the time taken to move between floors
}

void displayPassengers(Elevator *elevator) {
    printf("In this vessel of fate, the following silhouettes dwell:\n");
    for (int i = 0; i < elevator->numberOfPassengers; i++) {
        printf("- %s\n", elevator->passengers[i]->name);
    }
}

int main() {
    Elevator elevator;
    initElevator(&elevator);

    Passenger romeo = {"Romeo", 1};
    Passenger juliet = {"Juliet", 1};
    Passenger mercutio = {"Mercutio", 2};
    Passenger tybalt = {"Tybalt", 3};

    enterElevator(&elevator, &romeo);
    enterElevator(&elevator, &juliet);
    enterElevator(&elevator, &mercutio);
    enterElevator(&elevator, &tybalt);

    displayPassengers(&elevator);

    moveElevator(&elevator, 5);
    exitElevator(&elevator, &romeo);
    
    moveElevator(&elevator, 3);
    exitElevator(&elevator, &juliet);

    moveElevator(&elevator, 2);
    exitElevator(&elevator, &mercutio);

    moveElevator(&elevator, 4);
    exitElevator(&elevator, &tybalt);

    // conclude the tale
    printf("As the love between Romeo and Juliet flourishes on this floor,\n");
    printf("The elevator stands empty, and their hearts promise evermore!\n");
    
    return 0;
}