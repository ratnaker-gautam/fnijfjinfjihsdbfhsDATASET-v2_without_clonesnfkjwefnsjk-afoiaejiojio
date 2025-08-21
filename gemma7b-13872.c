//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: lively
#include <stdlib.h>
#include <time.h>

int main()
{
    // Define a 2D array to store traffic light status
    int traffic_lights[5][5] = {{0, 0, 0, 0, 0},
                              {1, 0, 0, 0, 0},
                              {0, 1, 0, 0, 0},
                              {0, 0, 1, 0, 0},
                              {0, 0, 0, 1, 0}};

    // Initialize the timer
    srand(time(NULL));
    int timer = 0;

    // Simulate traffic flow for 10 minutes
    for (int minutes = 0; minutes < 10; minutes++)
    {
        // Increment the timer
        timer++;

        // Flash the traffic lights
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (traffic_lights[i][j] == 1)
                {
                    traffic_lights[i][j] = 2;
                }
                else if (traffic_lights[i][j] == 2)
                {
                    traffic_lights[i][j] = 0;
                }
            }
        }

        // Randomly choose a pedestrian crossing
        int pedestrian_crossing = rand() % 5;

        // If the pedestrian crossing is busy, wait for a while
        if (traffic_lights[pedestrian_crossing][0] == 1)
        {
            sleep(rand() % 3);
        }

        // Update the traffic light status
        traffic_lights[pedestrian_crossing][0] = 1;
    }

    return 0;
}