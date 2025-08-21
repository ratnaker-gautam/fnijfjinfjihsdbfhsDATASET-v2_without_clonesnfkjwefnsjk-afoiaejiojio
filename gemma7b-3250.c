//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int floor_num, current_floor, direction, num_passengers, i;
    char direction_str[20];

    // Initialize variables
    floor_num = 1;
    current_floor = 1;
    direction = 0;
    num_passengers = 0;

    // Create a loop to simulate the elevator movement
    while (1)
    {
        // Get the direction of travel
        printf("Enter direction (up/down): ");
        scanf("%s", direction_str);

        // Convert the direction string to an integer
        if (strcmp(direction_str, "up") == 0)
        {
            direction = 1;
        }
        else if (strcmp(direction_str, "down") == 0)
        {
            direction = -1;
        }
        else
        {
            printf("Invalid input.\n");
            continue;
        }

        // Get the number of passengers
        printf("Enter number of passengers: ");
        scanf("%d", &num_passengers);

        // Calculate the destination floor
        int destination_floor = current_floor + direction * num_passengers;

        // Move the elevator to the destination floor
        for (i = 0; i < num_passengers; i++)
        {
            current_floor++;
            printf("Elevator moving to floor %d.\n", current_floor);
        }

        // Drop off the passengers
        num_passengers = 0;

        // Check if the elevator is at the top or bottom floor
        if (current_floor == floor_num)
        {
            printf("Elevator reached top floor.\n");
            break;
        }
        else if (current_floor == 1)
        {
            printf("Elevator reached bottom floor.\n");
            break;
        }
    }

    return 0;
}