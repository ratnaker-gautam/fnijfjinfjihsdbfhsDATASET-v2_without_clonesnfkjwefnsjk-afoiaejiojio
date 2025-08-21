//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int passengers;
} Elevator;

typedef struct {
    int floor;
    int passengers;
} Passenger;

int getFloor(int num) {
    return num * 10;
}

int getPassengers(int num) {
    return num * 3;
}

int main() {
    srand(time(NULL));

    Elevator myElevator;
    myElevator.floor = rand() % 10;
    myElevator.passengers = rand() % 10;

    Passenger myPassenger;
    myPassenger.floor = rand() % 10;
    myPassenger.passengers = rand() % 10;

    printf("Welcome to the Medieval Elevator Simulation!\n");
    printf("Your elevator is currently on floor %d with %d passengers.\n", myElevator.floor, myElevator.passengers);
    printf("A passenger has entered the elevator, asking to go to floor %d.\n", myPassenger.floor);
    printf("Your elevator currently has %d passengers.\n", myElevator.passengers + myPassenger.passengers);

    if (myElevator.floor == myPassenger.floor) {
        myElevator.passengers += myPassenger.passengers;
        myPassenger.passengers = 0;
        printf("Elevator arrived at destination, passenger is on the right floor.\n");
    } else {
        myElevator.passengers += myPassenger.passengers;
        printf("Elevator arrived at destination, passenger is on the wrong floor.\n");
    }

    printf("Your elevator is now on floor %d with %d passengers.\n", myElevator.floor, myElevator.passengers);
    return 0;
}