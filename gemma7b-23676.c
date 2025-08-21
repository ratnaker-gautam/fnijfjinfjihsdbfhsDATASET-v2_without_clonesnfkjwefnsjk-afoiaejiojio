//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

int main()
{

    int num_lanes = 3;
    int num_cars = 10;
    int current_lane = 0;
    int car_speed = 5;
    int distance_travelled = 0;

    // Create an array of cars
    struct car
    {
        int position;
        int lane;
        int direction;
    } cars[num_cars];

    // Initialize the cars
    for (int i = 0; i < num_cars; i++)
    {
        cars[i].position = 0;
        cars[i].lane = current_lane;
        cars[i].direction = 1;
    }

    // Simulate traffic flow
    while (distance_travelled < 100)
    {
        // Move the cars
        for (int i = 0; i < num_cars; i++)
        {
            cars[i].position++;
            if (cars[i].position >= num_lanes)
            {
                cars[i].position = 0;
                cars[i].lane++;
            }
        }

        // Update the current lane
        if (current_lane < num_lanes - 1)
        {
            current_lane++;
        }

        // Increment the distance travelled
        distance_travelled++;

        // Print the traffic flow
        printf("Lane: %d, Distance Travelled: %d\n", current_lane, distance_travelled);
    }

    return 0;
}