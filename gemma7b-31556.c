//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdlib.h>
#include <stdio.h>

int main()
{
    // Traffic Light Simulation
    int traffic_light_status = 0; // 0 - Red, 1 - Yellow, 2 - Green

    // Car Simulation
    int car_position = 0; // 0 - Left Lane, 1 - Middle Lane, 2 - Right Lane

    // Simulation Loop
    while (1)
    {
        // Traffic Light Logic
        if (traffic_light_status == 0)
        {
            printf("Red light is on.\n");
            traffic_light_status = 1;
        }
        else if (traffic_light_status == 1)
        {
            printf("Yellow light is on.\n");
            traffic_light_status = 2;
        }
        else if (traffic_light_status == 2)
        {
            printf("Green light is on.\n");
            traffic_light_status = 0;
        }

        // Car Movement Logic
        switch (car_position)
        {
            case 0:
                printf("Car is on the left lane.\n");
                car_position = 1;
                break;
            case 1:
                printf("Car is on the middle lane.\n");
                car_position = 2;
                break;
            case 2:
                printf("Car is on the right lane.\n");
                car_position = 0;
                break;
        }

        // Pause for 2 seconds
        sleep(2);
    }

    return 0;
}