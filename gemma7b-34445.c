//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOOR 10

typedef struct Elevator
{
    int currentFloor;
    int targetFloor;
    int passengers;
    int direction;
} Elevator;

Elevator elevator;

void moveElevator()
{
    int floorChange = elevator.targetFloor - elevator.currentFloor;

    if (floorChange > 0)
    {
        elevator.direction = 1;
    }
    else if (floorChange < 0)
    {
        elevator.direction = -1;
    }

    elevator.currentFloor += elevator.direction * floorChange;

    if (elevator.currentFloor == elevator.targetFloor)
    {
        elevator.passengers = 0;
    }
}

int main()
{
    elevator.currentFloor = 1;
    elevator.targetFloor = 5;
    elevator.passengers = 3;

    moveElevator();

    printf("Current floor: %d\n", elevator.currentFloor);
    printf("Target floor: %d\n", elevator.targetFloor);
    printf("Passengers: %d\n", elevator.passengers);

    return 0;
}