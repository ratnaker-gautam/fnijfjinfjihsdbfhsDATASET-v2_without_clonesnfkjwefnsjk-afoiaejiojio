//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int floor, currentFloor = 1, direction, passengers = 0;
    char destination;

    printf("Welcome to the Baker Street Lift!\n");
    printf("Current floor: %d\n", currentFloor);

    // Loop until the user enters a valid direction
    while (direction != 0 && direction != 1 && direction != 2)
    {
        printf("Please enter the direction (0 for up, 1 for down, 2 for stop): ");
        scanf("%d", &direction);
    }

    // Check if the direction is up or down
    if (direction == 0)
    {
        // Increment the current floor
        currentFloor++;

        // Check if the floor is the top floor
        if (currentFloor == 5)
        {
            printf("You have reached the top floor!\n");
        }
        else
        {
            printf("Moving up to floor %d...\n", currentFloor);
        }
    }
    else if (direction == 1)
    {
        // Decrement the current floor
        currentFloor--;

        // Check if the floor is the ground floor
        if (currentFloor == 0)
        {
            printf("You have reached the ground floor!\n");
        }
        else
        {
            printf("Moving down to floor %d...\n", currentFloor);
        }
    }

    // Get the user's destination
    printf("Please enter your destination letter (A-E): ");
    scanf("%c", &destination);

    // Check if the user's destination is the same as their current floor
    if (destination == 'A' && currentFloor == 1)
    {
        printf("You are already on floor A!\n");
    }
    else
    {
        // Increment the number of passengers
        passengers++;

        // Print a message indicating the user's destination
        printf("Destination: Floor A\n");
        printf("Please wait for the elevator...\n");

        // Simulate the elevator moving to the destination floor
        for (int i = 0; i < passengers; i++)
        {
            printf("Ding!\n");
            sleep(1);
        }

        // Decrement the number of passengers
        passengers--;

        // Print a message indicating the user's arrival
        printf("You have arrived on floor A!\n");
    }

    return 0;
}