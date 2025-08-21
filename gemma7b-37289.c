//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main()
{
    int i, j, k;
    int num_vehicles = 10;
    int road_length = 100;
    int current_position[num_vehicles];
    int direction[num_vehicles];
    int speed[num_vehicles];

    // Initialize the current position, direction, and speed of each vehicle
    for (i = 0; i < num_vehicles; i++)
    {
        current_position[i] = rand() % road_length;
        direction[i] = rand() % 2;
        speed[i] = rand() % 5 + 1;
    }

    // Simulate traffic flow for a number of steps
    for (k = 0; k < 1000; k++)
    {
        // Move each vehicle
        for (i = 0; i < num_vehicles; i++)
        {
            current_position[i] += direction[i] * speed[i];

            // If the vehicle reaches the end of the road, change its direction
            if (current_position[i] >= road_length)
            {
                direction[i] *= -1;
            }

            // If the vehicle reaches the beginning of the road, change its direction
            if (current_position[i] <= 0)
            {
                direction[i] *= -1;
            }
        }

        // Print the current position of each vehicle
        for (i = 0; i < num_vehicles; i++)
        {
            printf("Vehicle %d is at position %d.\n", i, current_position[i]);
        }

        printf("\n");
    }

    return 0;
}