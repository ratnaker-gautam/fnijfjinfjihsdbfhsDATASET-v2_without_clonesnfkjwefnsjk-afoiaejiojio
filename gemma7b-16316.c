//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define the elevator floor numbers
    int floors = 10;

    // Create an array to store the elevator's current floor
    int currentFloor = 0;

    // Define the elevator's direction (up or down)
    int direction = 0;

    // Create a loop to simulate the elevator movement
    while (currentFloor != floors - 1)
    {
        // Get the user's input for the desired floor
        int desiredFloor = 0;

        // Validate the input
        if (desiredFloor < 0 || desiredFloor > floors)
        {
            printf("Invalid floor number.\n");
            continue;
        }

        // Calculate the direction and distance of travel
        int distance = abs(desiredFloor - currentFloor);

        // Move the elevator
        for (int i = 0; i < distance; i++)
        {
            currentFloor++;

            // Simulate the elevator stopping at each floor
            printf("Elevator stopped at floor %d.\n", currentFloor);
        }

        // Reset the direction if necessary
        if (desiredFloor > currentFloor)
        {
            direction = 0;
        }
        else if (desiredFloor < currentFloor)
        {
            direction = 1;
        }
    }

    // Print the final message
    printf("Elevator reached floor %d.\n", currentFloor);

    return 0;
}