//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n = 0;
    int traffic_light = 0;
    int car_position = 0;
    int speed = 0;

    // Traffic Light Array
    int traffic_light_array[3] = {0, 1, 0};

    // Car Position Array
    int car_position_array[5] = {0, 1, 2, 3, 4};

    // Speed Array
    int speed_array[5] = {2, 3, 4, 5, 6};

    // Simulation Loop
    while (n < 100)
    {
        // Print Current Traffic Light Status
        printf("Traffic Light Status: ");
        for (int i = 0; i < 3; i++)
        {
            printf("%d ", traffic_light_array[i]);
        }
        printf("\n");

        // Update Traffic Light
        traffic_light = (traffic_light + 1) % 3;
        traffic_light_array[traffic_light] = 1;

        // Update Car Position
        car_position = (car_position + speed) % 5;
        car_position_array[car_position] = 1;

        // Update Speed
        speed = speed_array[car_position];

        // Print Car Position
        printf("Car Position: ");
        for (int i = 0; i < 5; i++)
        {
            printf("%d ", car_position_array[i]);
        }
        printf("\n");

        // Increment Simulation Iteration
        n++;
    }

    return 0;
}