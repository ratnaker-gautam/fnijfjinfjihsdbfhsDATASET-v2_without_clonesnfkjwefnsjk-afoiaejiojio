//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL)); // seed random number generator

    int currentFloor = 0; // current floor
    int destinationFloor = 0; // destination floor
    int direction = 0; // 0 for up, 1 for down
    int elevatorState = 0; // 0 for open, 1 for closed

    while(1) // infinite loop
    {
        printf("Current floor: %d\n", currentFloor); // display current floor
        printf("Destination floor: %d\n", destinationFloor); // display destination floor
        printf("Direction: %d\n", direction); // display direction
        printf("Elevator state: %d\n", elevatorState); // display elevator state

        int userInput = getchar(); // get user input

        // handle user input
        switch(userInput)
        {
            case 'u': // go up
                if(currentFloor == destinationFloor) // already at destination
                    break;
                else if(direction == 0) // elevator is going down
                    direction = 1; // change direction to up
                else // elevator is going up
                    direction = 0; // change direction to down
                break;
            case 'd': // go down
                if(currentFloor == destinationFloor) // already at destination
                    break;
                else if(direction == 0) // elevator is going up
                    direction = 1; // change direction to down
                else // elevator is going down
                    direction = 0; // change direction to up
                break;
            case 'o': // open elevator
                elevatorState = 1; // set elevator state to open
                break;
            case 'c': // close elevator
                elevatorState = 0; // set elevator state to closed
                break;
            default:
                printf("Invalid input!\n");
                break;
        }

        // update elevator state
        switch(elevatorState)
        {
            case 1: // elevator is open
                if(currentFloor == destinationFloor) // at destination
                    elevatorState = 0; // set elevator state to closed
                else if(direction == 0) // elevator is going down
                    currentFloor++; // move down
                else if(direction == 1) // elevator is going up
                    currentFloor--; // move up
                break;
            case 0: // elevator is closed
                if(currentFloor == destinationFloor) // at destination
                    elevatorState = 1; // set elevator state to open
                break;
            default:
                printf("Invalid elevator state!\n");
                break;
        }
    }

    return 0;
}