//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int floor, currentFloor, direction, passengers, totalPassengers;
    char directionStr[20];

    // Initialize variables
    floor = 1;
    currentFloor = 1;
    direction = 0;
    passengers = 0;
    totalPassengers = 0;

    // Create a loop to simulate the elevator movement
    while (passengers < totalPassengers)
    {
        // Get the direction of travel
        printf("Enter direction (up/down): ");
        scanf("%s", directionStr);

        // Convert the direction string to an integer
        if (strcmp(directionStr, "up") == 0)
        {
            direction = 1;
        }
        else if (strcmp(directionStr, "down") == 0)
        {
            direction = -1;
        }

        // Move the elevator
        if (direction == 1)
        {
            currentFloor++;
        }
        else if (direction == -1)
        {
            currentFloor--;
        }

        // Update the total number of passengers
        totalPassengers++;

        // Print the current floor
        printf("Current floor: %d\n", currentFloor);
    }

    // End of loop

    // Print a message to the user
    printf("Thank you for using the elevator!\n");

    return 0;
}