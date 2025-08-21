//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Traffic Light Simulation
    time_t t;
    srand(time(NULL));
    int current_light = 0;
    int next_light = 1;
    int vehicles_at_intersection = 0;
    int num_vehicles = 10;

    // Vehicle Movement Simulation
    for (int i = 0; i < num_vehicles; i++)
    {
        int direction = rand() % 2; // 0 for left, 1 for right
        int speed = rand() % 5 + 1;
        int distance = rand() % 100;

        // Move vehicle
        for (int j = 0; j < distance; j++)
        {
            // Check if vehicle reaches intersection
            if (direction == 0 && vehicles_at_intersection < num_vehicles)
            {
                vehicles_at_intersection++;
            }
            else if (direction == 1 && vehicles_at_intersection > 0)
            {
                vehicles_at_intersection--;
            }

            // Sleep for a random amount of time
            sleep(speed);
        }
    }

    // Traffic Light Control
    while (1)
    {
        // Change traffic light status
        current_light = next_light;
        next_light = (current_light + 1) % 3;

        // Wait for vehicles to cross the intersection
        if (vehicles_at_intersection == 0)
        {
            printf("Traffic light %d is green.\n", current_light);
            sleep(5);
        }
    }

    return 0;
}