//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdlib.h>
#include <stdio.h>

int main()
{
    int n = 10;
    int traffic_lights[n];
    int cars[n];
    int i, j, k;

    for (i = 0; i < n; i++)
    {
        traffic_lights[i] = 0;
        cars[i] = 0;
    }

    printf("Press any key to start:");
    getchar();

    while (1)
    {
        for (k = 0; k < n; k++)
        {
            // Cars move forward
            if (cars[k] > 0)
            {
                cars[k]--;
            }

            // Traffic lights change
            if (traffic_lights[k] == 0)
            {
                traffic_lights[k] = 1;
            }
            else if (traffic_lights[k] == 1)
            {
                traffic_lights[k] = 2;
            }
            else if (traffic_lights[k] == 2)
            {
                traffic_lights[k] = 0;
            }

            // Cars spawn
            if (rand() % 100 < 20)
            {
                cars[k]++;
            }
        }

        // Print the traffic light status
        for (i = 0; i < n; i++)
        {
            switch (traffic_lights[i])
            {
                case 0:
                    printf("Traffic light %d is red.\n", i + 1);
                    break;
                case 1:
                    printf("Traffic light %d is yellow.\n", i + 1);
                    break;
                case 2:
                    printf("Traffic light %d is green.\n", i + 1);
                    break;
            }
        }

        // Pause
        sleep(1);
    }

    return 0;
}