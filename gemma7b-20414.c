//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Traffic light controller
    int traffic_light = 0;

    // Vehicle queue
    int vehicle_queue_front = 0;
    int vehicle_queue_rear = -1;

    // Vehicles
    int num_vehicles = 0;
    struct vehicle
    {
        int position;
        int direction;
    } vehicles[100];

    // Simulation clock
    int clock = 0;

    // Main simulation loop
    while (1)
    {
        // Clock tick
        clock++;

        // Check if the traffic light is red
        if (traffic_light == 0)
        {
            // Vehicles move forward
            for (int i = 0; i < num_vehicles; i++)
            {
                if (vehicles[i].direction == 1)
                {
                    vehicles[i].position++;
                }
            }

            // Add a new vehicle to the queue
            vehicle_queue_rear++;
            vehicles[vehicle_queue_rear].position = 0;
            vehicles[vehicle_queue_rear].direction = 1;
            num_vehicles++;
        }

        // Check if the traffic light is yellow
        else if (traffic_light == 1)
        {
            // Vehicles slow down
            for (int i = 0; i < num_vehicles; i++)
            {
                if (vehicles[i].direction == 1)
                {
                    vehicles[i].position--;
                }
            }
        }

        // Check if the traffic light is green
        else if (traffic_light == 2)
        {
            // Vehicles move forward
            for (int i = 0; i < num_vehicles; i++)
            {
                if (vehicles[i].direction == 1)
                {
                    vehicles[i].position++;
                }
            }
        }

        // Update the traffic light
        traffic_light = (traffic_light + 1) % 3;

        // Print the traffic light status
        printf("Traffic light: %d\n", traffic_light);

        // Print the vehicle queue
        printf("Vehicle queue:**\n");
        for (int i = 0; i < num_vehicles; i++)
        {
            printf("Position: %d, Direction: %d\n", vehicles[i].position, vehicles[i].direction);
        }

        // Pause for a bit
        sleep(1);
    }

    return 0;
}