//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int floor, currentFloor, direction, passengers, i;
    char directionStr[20];

    // Initialize variables
    floor = 1;
    currentFloor = 1;
    direction = 0;
    passengers = 0;

    // Create a loop to simulate the elevator movement
    while ( passengers)
    {
        // Get the direction of travel
        printf("Enter the direction of travel (up/down): ");
        scanf("%s", directionStr);

        // Check if the direction is valid
        if (strcmp(directionStr, "up") == 0)
        {
            direction = 1;
        }
        else if (strcmp(directionStr, "down") == 0)
        {
            direction = -1;
        }
        else
        {
            printf("Invalid direction.\n");
            continue;
        }

        // Get the floor number
        printf("Enter the floor number you want to go to: ");
        scanf("%d", &floor);

        // Check if the floor is within the range
        if (floor < 1 || floor > 10)
        {
            printf("Invalid floor number.\n");
            continue;
        }

        // Calculate the number of floors to travel
        int floorsToTravel = abs(floor - currentFloor);

        // Move the elevator
        for (i = 0; i < floorsToTravel; i++)
        {
            currentFloor += direction;
            printf("The elevator is on floor %d.\n", currentFloor);
        }

        // Passengers disembark
        passengers--;

        // Check if the elevator is still running
        if (passengers)
        {
            printf("Please wait for the next passenger.\n");
        }
    }

    // Print the final message
    printf("Thank you for using the elevator.\n");

    return 0;
}