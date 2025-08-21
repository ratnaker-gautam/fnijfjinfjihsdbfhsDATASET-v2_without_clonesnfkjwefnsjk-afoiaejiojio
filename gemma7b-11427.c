//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define traffic light status
    int traffic_light_status = 0;

    // Define number of vehicles
    int num_vehicles = 0;

    // Define vehicle speed
    int vehicle_speed = 0;

    // Simulate traffic flow
    while (1)
    {
        // Display traffic light status
        switch (traffic_light_status)
        {
            case 0:
                printf("Traffic light is red.\n");
                break;
            case 1:
                printf("Traffic light is yellow.\n");
                break;
            case 2:
                printf("Traffic light is green.\n");
                break;
        }

        // Increase number of vehicles if green light is on
        if (traffic_light_status == 2)
        {
            num_vehicles++;
        }

        // Reduce speed of vehicles if red light is on
        if (traffic_light_status == 0)
        {
            vehicle_speed--;
        }

        // Move vehicles forward if green light is on
        if (traffic_light_status == 2)
        {
            vehicle_speed++;
        }

        // Display number of vehicles
        printf("Number of vehicles: %d\n", num_vehicles);

        // Display vehicle speed
        printf("Vehicle speed: %d\n", vehicle_speed);

        // Pause for 1 second
        sleep(1);

        // Increment traffic light status
        traffic_light_status++;

        // If traffic light status reaches end, start over
        if (traffic_light_status == 3)
        {
            traffic_light_status = 0;
        }
    }

    return 0;
}