//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

struct elevator {
    int currentFloor;
    int destinationFloor;
    int currentDirection;
    int passengers;
    int maxPassengers;
    int floors;
};

int main() {
    struct elevator elevator;
    elevator.currentFloor = 0;
    elevator.destinationFloor = 5;
    elevator.currentDirection = 0; // 0 for down, 1 for up
    elevator.passengers = 0;
    elevator.maxPassengers = 5;
    elevator.floors = 6;

    while (elevator.currentFloor!= elevator.destinationFloor) {
        printf("Current floor: %d\n", elevator.currentFloor);
        printf("Destination floor: %d\n", elevator.destinationFloor);
        printf("Current direction: %d\n", elevator.currentDirection);
        printf("Passengers: %d\n", elevator.passengers);
        printf("Max passengers: %d\n", elevator.maxPassengers);

        if (elevator.currentDirection == 0) { // down
            elevator.currentFloor--;
        } else { // up
            elevator.currentFloor++;
        }

        if (elevator.currentFloor < 0 || elevator.currentFloor > elevator.floors) {
            printf("Elevator has reached its limits.\n");
            break;
        }

        if (elevator.passengers < elevator.maxPassengers && elevator.currentFloor == elevator.destinationFloor) {
            elevator.passengers++;
            printf("A passenger enters the elevator.\n");
        } else if (elevator.passengers > 0 && elevator.currentFloor!= elevator.destinationFloor) {
            elevator.passengers--;
            printf("A passenger exits the elevator.\n");
        }

        printf("Press any key to continue.\n");
        getchar();
    }

    printf("Elevator has reached its destination.\n");
    return 0;
}