//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define MAX_SPEED 10
#define TIME_STEP 0.1

int main()
{
    // Initialize traffic light
    int traffic_light = 0;

    // Create an array of vehicles
    struct Vehicle
    {
        int position;
        int speed;
        int lane;
    } vehicles[10];

    // Initialize the vehicles
    for (int i = 0; i < 10; i++)
    {
        vehicles[i].position = 0;
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].lane = rand() % NUM_LANE;
    }

    // Simulate traffic flow
    while (1)
    {
        // Update the traffic light
        traffic_light = (traffic_light + 1) % 3;

        // Move the vehicles
        for (int i = 0; i < 10; i++)
        {
            vehicles[i].position += vehicles[i].speed * TIME_STEP;

            // Check if the vehicle has reached its destination
            if (vehicles[i].position >= 100)
            {
                vehicles[i].speed = 0;
            }

            // Change lanes if necessary
            if (vehicles[i].lane != rand() % NUM_LANE)
            {
                vehicles[i].lane = rand() % NUM_LANE;
            }
        }

        // Print the traffic flow
        for (int i = 0; i < 10; i++)
        {
            printf("Vehicle %d: position %d, speed %d, lane %d\n", i, vehicles[i].position, vehicles[i].speed, vehicles[i].lane);
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}