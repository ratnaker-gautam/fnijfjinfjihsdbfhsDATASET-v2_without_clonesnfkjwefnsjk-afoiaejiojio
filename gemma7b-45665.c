//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

    // Define Traffic Light Array
    int traffic_light[4] = {0, 0, 0, 0};

    // Initialize Traffic Light Timer
    int timer = 0;

    // Begin Traffic Flow Simulation
    while (1)
    {

        // Increment Timer
        timer++;

        // Update Traffic Light Status
        if (timer % 5 == 0)
        {
            traffic_light[0]++;
            traffic_light[1]++;
            traffic_light[2]++;
            traffic_light[3]++;

            if (traffic_light[0] > 1)
            {
                traffic_light[0] = 0;
            }
            if (traffic_light[1] > 1)
            {
                traffic_light[1] = 0;
            }
            if (traffic_light[2] > 1)
            {
                traffic_light[2] = 0;
            }
            if (traffic_light[3] > 1)
            {
                traffic_light[3] = 0;
            }
        }

        // Display Traffic Light Status
        printf("Traffic Light Status:\n");
        for (int i = 0; i < 4; i++)
        {
            printf("Lane %d: ", i + 1);
            switch (traffic_light[i])
            {
                case 0:
                    printf("Red\n");
                    break;
                case 1:
                    printf("Yellow\n");
                    break;
                case 2:
                    printf("Green\n");
                    break;
            }
        }

        // Pause for Visual Display
        system("pause");

    }

    return 0;
}