//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: immersive
#include <stdlib.h>
#include <time.h>

int main()
{
    // Define traffic light timings
    int red_time = 10;
    int yellow_time = 5;
    int green_time = 15;

    // Create a 2D array to simulate traffic flow
    int traffic_flow[5][5] = {{0, 1, 1, 0, 0},
                              {0, 0, 0, 0, 1},
                              {1, 0, 0, 0, 1},
                              {0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Initialize timer
    int timer = 0;

    // Simulate traffic flow
    while (1)
    {
        // Update timer
        timer++;

        // Display traffic light status
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (traffic_flow[i][j] == 1)
                {
                    printf("Traffic light at (%d, %d) is red.\n", i, j);
                }
                else if (traffic_flow[i][j] == 2)
                {
                    printf("Traffic light at (%d, %d) is yellow.\n", i, j);
                }
                else if (traffic_flow[i][j] == 3)
                {
                    printf("Traffic light at (%d, %d) is green.\n", i, j);
                }
            }
        }

        // Check if timer has reached the end of the cycle
        if (timer % (red_time + yellow_time + green_time) == 0)
        {
            // Reset timer
            timer = 0;

            // Toggle traffic flow
            for (int i = 0; i < 5; i++)
            {
                for (int j = 0; j < 5; j++)
                {
                    traffic_flow[i][j] ^= 1;
                }
            }
        }

        // Sleep for a while
        sleep(1);
    }
}