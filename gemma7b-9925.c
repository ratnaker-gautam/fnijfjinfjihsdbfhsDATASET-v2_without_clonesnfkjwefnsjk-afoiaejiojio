//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car
{
    int lane;
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars)
{
    int time = 0;
    int simulationTime = 1000;

    while (time < simulationTime)
    {
        // Update car positions
        for (int i = 0; i < numCars; i++)
        {
            cars[i].position += cars[i].speed * time / simulationTime;

            // Check if car has reached its destination
            if (cars[i].position >= MAX_LANE * MAX_CARS)
            {
                cars[i].direction = -1;
            }
        }

        // Change direction of cars
        for (int i = 0; i < numCars; i++)
        {
            if (cars[i].direction == -1)
            {
                cars[i].lane = (cars[i].lane - 1) % MAX_LANE;
                cars[i].speed = -cars[i].speed;
            }
        }

        // Increment time
        time++;
    }

    // Print final positions of cars
    for (int i = 0; i < numCars; i++)
    {
        printf("Car %d is at position %d in lane %d\n", i + 1, cars[i].position, cars[i].lane);
    }
}

int main()
{
    Car cars[MAX_CARS];

    // Initialize cars
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = 0;
        cars[i].position = 0;
        cars[i].speed = 1;
        cars[i].direction = 1;
    }

    // Simulate traffic flow
    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}