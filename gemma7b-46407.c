//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Define traffic light status
    int traffic_light_status = 0;

    // Define number of cars in each lane
    int lane_1_cars = 0;
    int lane_2_cars = 0;
    int lane_3_cars = 0;

    // Define car movement direction
    int direction = 1;

    // Simulate traffic flow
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

        // Move cars
        switch (direction)
        {
            case 1:
                lane_1_cars++;
                lane_2_cars--;
                break;
            case -1:
                lane_1_cars--;
                lane_2_cars++;
                break;
        }

        // Update traffic light status
        traffic_light_status++;

        // Pause for 2 seconds
        sleep(2);

        // Check if traffic light has changed to green and cars are waiting in lane 3
        if (traffic_light_status == 2 && lane_3_cars > 0)
        {
            // Allow cars to enter lane 3
            direction = -1;
        }
    }
}