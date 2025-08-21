//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOOR 10

typedef struct Elevator
{
    int currentFloor;
    int destinationFloor;
    int passengers;
    int direction;
} Elevator;

void moveElevator(Elevator *elevator)
{
    int currentFloor = elevator->currentFloor;
    int destinationFloor = elevator->destinationFloor;

    if (currentFloor == destinationFloor)
    {
        printf("The elevator has reached its destination floor.\n");
        elevator->passengers = 0;
        elevator->direction = 0;
    }
    else
    {
        int direction = elevator->direction;
        int nextFloor = currentFloor + direction;

        if (nextFloor > MAX_FLOOR || nextFloor < 1)
        {
            direction = -direction;
            nextFloor = currentFloor - direction;
        }

        elevator->currentFloor = nextFloor;
        printf("The elevator is moving to floor %d.\n", nextFloor);
    }
}

int main()
{
    Elevator elevator;
    elevator.currentFloor = 1;
    elevator.destinationFloor = 5;
    elevator.passengers = 2;
    elevator.direction = 1;

    moveElevator(&elevator);
    moveElevator(&elevator);
    moveElevator(&elevator);

    return 0;
}