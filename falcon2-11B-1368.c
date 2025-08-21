//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 0 and 1
double rand_double(void)
{
    return ((double)rand() / RAND_MAX);
}

// Function to simulate the flow of cars
void car_flow(int num_cars, int num_lanes, int lane_width, int duration)
{
    int car_idx = 0;
    int lane_idx = 0;
    int current_time = 0;

    srand(time(NULL)); // Seed the random number generator

    while (current_time < duration)
    {
        double car_speed = (rand_double() * lane_width) + 1; // Random car speed between 1 and lane width
        double car_gap = (rand_double() * (lane_width - 1)) + 1; // Random car gap between 1 and lane width - 1

        // Move cars in the lanes
        for (int i = 0; i < num_lanes; i++)
        {
            if (car_idx < num_cars)
            {
                if (car_idx == 0)
                {
                    printf("%d: ", car_idx);
                }
                else
                {
                    printf(" %d: ", car_idx);
                }
                printf("%d\n", car_idx);
                car_idx++;
            }
        }

        printf("Time %d\n", current_time);

        for (int i = 0; i < num_lanes; i++)
        {
            if (lane_idx < num_cars)
            {
                if (lane_idx == 0)
                {
                    printf("%d: ", lane_idx);
                }
                else
                {
                    printf(" %d: ", lane_idx);
                }
                printf("%d\n", lane_idx);
                lane_idx++;
            }
        }

        current_time++;
    }
}

int main()
{
    int num_cars = 10;
    int num_lanes = 2;
    int lane_width = 4;
    int duration = 100;

    car_flow(num_cars, num_lanes, lane_width, duration);

    return 0;
}