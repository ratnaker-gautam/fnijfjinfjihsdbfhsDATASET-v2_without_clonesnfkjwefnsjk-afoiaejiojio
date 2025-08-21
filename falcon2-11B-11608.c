//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int passengers;
    int totalPassengers;
} Elevator;

int main() {
    Elevator elevator;
    elevator.floor = 1;
    elevator.passengers = 0;
    elevator.totalPassengers = 0;

    int floors[10];
    for (int i = 0; i < 10; i++) {
        floors[i] = rand() % 10 + 1;
    }

    srand(time(NULL));

    int currentFloor = elevator.floor;
    int currentPassengers = elevator.passengers;

    int currentDirection = 1; // 1 = up, -1 = down

    while (currentFloor!= 0 && currentPassengers!= 0) {
        int randomPassenger = rand() % currentPassengers;
        if (randomPassenger == 0) {
            elevator.passengers--;
            printf("A passenger leaves the elevator.\n");
        } else {
            int passengerFloor = rand() % currentPassengers + 1;
            elevator.passengers--;
            printf("A passenger enters the elevator on floor %d.\n", passengerFloor);
            elevator.floor = passengerFloor;
            elevator.totalPassengers++;
            if (currentDirection == 1) {
                currentFloor--;
                elevator.floor = currentFloor;
            } else {
                currentFloor++;
                elevator.floor = currentFloor;
            }
        }
        printf("Current floor: %d, current passengers: %d, total passengers: %d\n", elevator.floor, elevator.passengers, elevator.totalPassengers);
    }

    printf("End of simulation\n");

    return 0;
}