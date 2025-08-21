//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

int main()
{
    int i, j, k, l, nCars = 0, trafficLight = 0, timer = 0;
    int carPos[MAX_CARS] = {0};
    int carSpeed[MAX_CARS] = {0};

    srand(time(NULL));

    // Create a random number of cars between 1 and 10
    nCars = rand() % 10 + 1;

    // Initialize car positions and speeds
    for (i = 0; i < nCars; i++)
    {
        carPos[i] = rand() % ROAD_LENGTH;
        carSpeed[i] = rand() % 5 + 1;
    }

    // Traffic light simulation
    while (1)
    {
        // Timer increments
        timer++;

        // Change traffic light status after 5 seconds
        if (timer % 5 == 0)
        {
            trafficLight = (trafficLight + 1) % 3;
        }

        // Move cars
        for (i = 0; i < nCars; i++)
        {
            carPos[i] += carSpeed[i] * timer;

            // If car reaches the end of the road, it changes direction
            if (carPos[i] >= ROAD_LENGTH)
            {
                carSpeed[i] *= -1;
            }

            // If car reaches the beginning of the road, it changes direction
            if (carPos[i] <= 0)
            {
                carSpeed[i] *= -1;
            }
        }

        // Print car positions
        for (i = 0; i < nCars; i++)
        {
            printf("Car %d is at position %d\n", i + 1, carPos[i]);
        }

        // Pause for 1 second
        sleep(1);
    }

    return 0;
}