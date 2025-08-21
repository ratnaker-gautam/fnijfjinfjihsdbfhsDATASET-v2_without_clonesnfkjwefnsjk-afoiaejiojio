//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Define traffic light status
    int trafficLightStatus = 0;

    // Define number of cars
    int numCars = 0;

    // Create a loop to simulate traffic flow
    while (1)
    {
        // Randomly generate a car
        if (rand() % 10 == 0)
        {
            numCars++;
        }

        // Update traffic light status
        switch (trafficLightStatus)
        {
            case 0:
                trafficLightStatus = 1;
                break;
            case 1:
                trafficLightStatus = 2;
                break;
            case 2:
                trafficLightStatus = 0;
                break;
        }

        // Simulate car movement
        for (int i = 0; i < numCars; i++)
        {
            switch (trafficLightStatus)
            {
                case 0:
                    printf("Car %d is waiting at the intersection.\n", i);
                    break;
                case 1:
                    printf("Car %d is moving forward.\n", i);
                    break;
                case 2:
                    printf("Car %d has reached its destination.\n", i);
                    numCars--;
                    break;
            }
        }

        // Pause for a random amount of time
        sleep(rand() % 5);
    }
}