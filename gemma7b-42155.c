//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void elevator_simulation()
{
    // Define the number of floors
    int num_floors = 10;

    // Create an array of floor buttons
    int floor_buttons[num_floors];

    // Initialize the floor buttons
    for (int i = 0; i < num_floors; i++)
    {
        floor_buttons[i] = 0;
    }

    // Get the current floor
    int current_floor = 0;

    // Simulate the elevator movement
    while (1)
    {
        // Display the current floor
        printf("Current floor: %d\n", current_floor);

        // Check if the elevator is stopped at the requested floor
        if (floor_buttons[current_floor] == 1)
        {
            // Stop the elevator
            printf("Elevator stopped.\n");

            // Reset the floor button
            floor_buttons[current_floor] = 0;

            // Get the next floor request
            int next_floor = rand() % num_floors;

            // Move the elevator to the next floor
            current_floor = next_floor;

            // Start the elevator movement animation
            printf("Elevator moving to floor %d...\n", next_floor);
        }

        // Pause for a while
        sleep(1);
    }
}

int main()
{
    elevator_simulation();

    return 0;
}