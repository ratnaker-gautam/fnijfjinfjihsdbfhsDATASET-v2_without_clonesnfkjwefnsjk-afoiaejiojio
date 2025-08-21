//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

    // Define the traffic light status
    int trafficLightStatus = 0; // Red

    // Define the car positions
    int carPosition = 0; // Leftmost lane

    // Define the number of cars
    int numCars = 1;

    // Simulate traffic flow
    while (1)
    {

        // Display the traffic light status
        switch (trafficLightStatus)
        {
            case 0:
                printf("Traffic light is red.\n");
                break;
            case 1:
                printf("Traffic light is yellow.\n");
                break;
            case 2:
                printf("Traffic light is green.\n");
                break;
        }

        // Move the car forward
        carPosition++;

        // If the car reaches the rightmost lane, it turns left
        if (carPosition == numCars - 1)
        {
            carPosition = 0;
        }

        // Pause for a random amount of time
        srand(time(NULL));
        int pauseTime = rand() % 5;
        printf("Car is moving forward for %d seconds.\n", pauseTime);
        sleep(pauseTime);

        // Change the traffic light status
        trafficLightStatus = (trafficLightStatus + 1) % 3;
    }

    return 0;
}