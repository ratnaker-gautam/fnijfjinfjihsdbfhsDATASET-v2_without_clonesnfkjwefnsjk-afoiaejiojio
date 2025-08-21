//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5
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
                if (cars[i].position >= MAX_LANE)
                {
                    cars[i].direction = -1;
                }
                break;
            case -1:
                cars[i].position--;
                if (cars[i].position <= 0)
                {
                    cars[i].direction = 1;
                }
                break;
        }
    }
}

int main()
{
    Car cars[MAX_CARS];
    int numCars = 3;

    // Initialize the cars
    for (int i = 0; i < numCars; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    // Simulate traffic flow
    simulateTrafficFlow(cars, numCars);

    // Print the final positions of the cars
    for (int i = 0; i < numCars; i++)
    {
        printf("Car %d is at position %d in lane %d\n", i + 1, cars[i].position, cars[i].lane);
    }

    return 0;
}