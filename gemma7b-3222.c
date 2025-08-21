//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

int main()
{

    // Define traffic light status
    int trafficLight = 0;

    // Define number of cars in each lane
    int lane1 = 0;
    int lane2 = 0;
    int lane3 = 0;

    // Simulate traffic flow
    while (1)
    {
        // Display traffic light status
        switch (trafficLight)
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

        // Cars move forward
        switch (lane1)
        {
            case 0:
                lane1++;
                break;
            case 1:
                lane1++;
                break;
            case 2:
                lane1++;
                break;
        }

        switch (lane2)
        {
            case 0:
                lane2++;
                break;
            case 1:
                lane2++;
                break;
            case 2:
                lane2++;
                break;
        }

        switch (lane3)
        {
            case 0:
                lane3++;
                break;
            case 1:
                lane3++;
                break;
            case 2:
                lane3++;
                break;
        }

        // Randomly change traffic light status
        trafficLight = rand() % 3;

        // Pause for a while
        sleep(1);
    }

    return 0;
}