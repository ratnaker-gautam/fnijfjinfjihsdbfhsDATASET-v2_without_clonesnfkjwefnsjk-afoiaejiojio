//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num_vehicles = 10;
    int current_position = 0;
    int direction = 1;

    // Create an array of vehicles
    struct vehicle
    {
        int position;
        int speed;
    } vehicles[num_vehicles];

    // Initialize the vehicles
    for (int i = 0; i < num_vehicles; i++)
    {
        vehicles[i].position = current_position;
        vehicles[i].speed = rand() % 5 + 1;
    }

    // Simulate traffic flow
    while (1)
    {
        // Update the vehicles' positions
        for (int i = 0; i < num_vehicles; i++)
        {
            vehicles[i].position += direction * vehicles[i].speed;

            // If the vehicle reaches the end of the road, change direction
            if (vehicles[i].position >= 100 || vehicles[i].position <= 0)
            {
                direction *= -1;
            }
        }

        // Print the vehicles' positions
        for (int i = 0; i < num_vehicles; i++)
        {
            printf("Vehicle %d is at position %d.\n", i + 1, vehicles[i].position);
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}