//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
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

    // Create a loop to simulate traffic flow
    while (1)
    {
        // Display traffic light status
        printf("Traffic light status: ");
        switch (traffic_light_status)
        {
            case 0:
                printf("Red");
                break;
            case 1:
                printf("Yellow");
                break;
            case 2:
                printf("Green");
                break;
        }

        // Increment vehicle speed if green light is on
        if (traffic_light_status == 2)
        {
            vehicle_speed++;
        }

        // Display vehicle speed
        printf(", Vehicle speed: %d km/h", vehicle_speed);

        // Increment number of vehicles if green light is on
        if (traffic_light_status == 2)
        {
            num_vehicles++;
        }

        // Display number of vehicles
        printf(", Number of vehicles: %d", num_vehicles);

        // Pause for a while
        sleep(1);

        // Change traffic light status
        traffic_light_status++;

        // If traffic light status reaches the end, start over
        if (traffic_light_status == 3)
        {
            traffic_light_status = 0;
            num_vehicles = 0;
            vehicle_speed = 0;
        }
    }

    return 0;
}