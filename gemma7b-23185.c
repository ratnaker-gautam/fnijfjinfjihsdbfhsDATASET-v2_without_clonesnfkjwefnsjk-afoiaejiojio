//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num_lanes = 3;
    int num_cars = 5;
    int current_lane = 0;
    int speed = 5;
    int traffic_light_status = 0;

    // Create an array of cars
    struct car
    {
        int position;
        int direction;
    } cars[num_cars];

    // Initialize the cars
    for (int i = 0; i < num_cars; i++)
    {
        cars[i].position = 0;
        cars[i].direction = 1;
    }

    // Simulate traffic flow
    while (1)
    {
        // Update the traffic light status
        if (traffic_light_status == 0)
        {
            traffic_light_status = 1;
        }
        else if (traffic_light_status == 1)
        {
            traffic_light_status = 2;
        }
        else if (traffic_light_status == 2)
        {
            traffic_light_status = 0;
        }

        // Move the cars
        for (int i = 0; i < num_cars; i++)
        {
            switch (cars[i].direction)
            {
                case 1:
                    cars[i].position++;
                    break;
                case -1:
                    cars[i].position--;
                    break;
            }

            // Change lanes if necessary
            if (cars[i].position % num_lanes == 0)
            {
                current_lane++;
                if (current_lane == num_lanes)
                {
                    current_lane = 0;
                }
                cars[i].position = current_lane;
            }
        }

        // Print the traffic flow
        for (int i = 0; i < num_cars; i++)
        {
            printf("Car %d is in lane %d, position %d\n", i, cars[i].position, cars[i].direction);
        }

        // Sleep for a while
        sleep(speed);
    }

    return 0;
}