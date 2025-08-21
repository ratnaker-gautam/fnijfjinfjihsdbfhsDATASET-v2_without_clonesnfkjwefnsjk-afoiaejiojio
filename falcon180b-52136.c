//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: rigorous
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20

typedef struct {
    int destination;
    int currentFloor;
} Passenger;

void elevatorArrives(int floor) {
    printf("Elevator arrives at floor %d\n", floor);
}

void elevatorMoves(int direction) {
    if(direction == 1)
        printf("Elevator moving up\n");
    else
        printf("Elevator moving down\n");
}

void elevatorStops(int floor) {
    printf("Elevator stops at floor %d\n", floor);
}

int main() {
    srand(time(NULL));
    int numPassengers = rand() % MAX_PASSENGERS + 1;
    Passenger passengers[numPassengers];
    int i;

    for(i = 0; i < numPassengers; i++) {
        passengers[i].destination = rand() % MAX_FLOORS + 1;
        passengers[i].currentFloor = 0;
    }

    int elevatorFloor = 0;
    int elevatorDirection = 1;

    while(1) {
        if(elevatorFloor == passengers[0].destination) {
            elevatorStops(elevatorFloor);
            elevatorFloor = 0;
            elevatorDirection = -elevatorDirection;
        }
        else if(elevatorDirection == 1 && elevatorFloor < passengers[0].destination) {
            elevatorMoves(1);
            elevatorFloor++;
        }
        else if(elevatorDirection == -1 && elevatorFloor > passengers[0].destination) {
            elevatorMoves(-1);
            elevatorFloor--;
        }

        int j;
        for(j = 0; j < numPassengers; j++) {
            if(passengers[j].destination == elevatorFloor && elevatorDirection == 1) {
                elevatorStops(elevatorFloor);
                elevatorFloor = 0;
                elevatorDirection = -elevatorDirection;
            }
            else if(passengers[j].destination == elevatorFloor && elevatorDirection == -1) {
                elevatorStops(elevatorFloor);
                elevatorFloor = 0;
                elevatorDirection = -elevatorDirection;
            }
        }
    }

    return 0;
}