//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define traffic light status
    int traffic_light_status = 0; // Green

    // Define car position
    int car_position = 0; // Leftmost lane

    // Define car speed
    int car_speed = 0; // Stopped

    // Simulate traffic flow for 5 minutes
    int time = 0;
    while (time < 5)
    {
        // Display traffic light status
        switch (traffic_light_status)
        {
            case 0:
                printf("Traffic light is green.\n");
                break;
            case 1:
                printf("Traffic light is yellow.\n");
                break;
            case 2:
                printf("Traffic light is red.\n");
                break;
        }

        // Move car forward if traffic light is green
        if (traffic_light_status == 0 && car_speed == 0)
        {
            car_position++;
            car_speed = 1;
        }

        // Slow down car if traffic light is yellow
        if (traffic_light_status == 1 && car_speed > 0)
        {
            car_speed--;
        }

        // Stop car if traffic light is red
        if (traffic_light_status == 2 && car_speed > 0)
        {
            car_speed = 0;
            car_position--;
        }

        // Increment time
        time++;
    }

    // Print final car position
    printf("Car position: %d\n", car_position);

    return 0;
}