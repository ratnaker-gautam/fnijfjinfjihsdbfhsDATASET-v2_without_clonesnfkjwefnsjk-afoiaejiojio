//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int currentFloor;
    int passengers;
    int capacity;
} Elevator;

Elevator createElevator(int capacity) {
    Elevator newElevator;
    newElevator.floor = 1;
    newElevator.currentFloor = 1;
    newElevator.passengers = 0;
    newElevator.capacity = capacity;
    return newElevator;
}

int main() {
    Elevator elevator = createElevator(5);
    int floors = 5;
    int passengers = 0;
    int currentFloor = 1;

    while (passengers < floors) {
        srand(time(0));
        int randFloor = rand() % floors + 1;
        if (randFloor <= elevator.floor && randFloor >= elevator.currentFloor) {
            elevator.passengers++;
        } else {
            elevator.passengers--;
        }

        printf("Passengers: %d\n", elevator.passengers);
        printf("Current Floor: %d\n", elevator.currentFloor);

        elevator.currentFloor = (elevator.currentFloor + 1) % floors;
        if (elevator.currentFloor == 0) {
            elevator.currentFloor = floors - 1;
        }

        printf("Elevator moving to floor %d\n", elevator.currentFloor);
    }

    printf("Program ended.\n");

    return 0;
}