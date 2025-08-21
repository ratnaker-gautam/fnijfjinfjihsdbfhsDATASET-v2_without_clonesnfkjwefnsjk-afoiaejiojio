//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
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
    int i;
    for (i = 0; i < numCars; i++)
    {
        switch (cars[i].direction)
        {
            case 1:
                cars[i].position++;
                break;
            case -1:
                cars[i].position--;
                break;
        }

        if (cars[i].position >= MAX_LANE)
        {
            cars[i].direction = -1;
        }
        else if (cars[i].position <= 0)
        {
            cars[i].direction = 1;
        }
    }
}

int main()
{
    Car cars[MAX_CARS];
    int numCars = 5;

    // Initialize the cars
    for (int i = 0; i < numCars; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2 - 1;
    }

    // Simulate traffic flow for 10 seconds
    int time = 0;
    while (time < 10)
    {
        simulateTrafficFlow(cars, numCars);
        time++;
    }

    // Print the final positions of the cars
    for (int i = 0; i < numCars; i++)
    {
        printf("Car %d is at position %d in lane %d\n", i + 1, cars[i].position, cars[i].lane);
    }

    return 0;
}