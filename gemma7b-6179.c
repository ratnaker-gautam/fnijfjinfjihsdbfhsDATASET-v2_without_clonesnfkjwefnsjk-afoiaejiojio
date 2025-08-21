//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define traffic light status
    int traffic_light_status = 0;

    // Define car position
    int car_position = 0;

    // Define number of cars
    int num_cars = 1;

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

        // Move cars forward
        car_position++;
        if (car_position == num_cars)
        {
            car_position = 0;
        }

        // Change traffic light status
        traffic_light_status++;
        if (traffic_light_status == 3)
        {
            traffic_light_status = 0;
        }

        // Sleep for a while
        sleep(1);
    }
}