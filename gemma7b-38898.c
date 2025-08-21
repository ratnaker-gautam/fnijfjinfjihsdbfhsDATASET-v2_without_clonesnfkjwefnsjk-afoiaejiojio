//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, j, k, traffic_light, car_location, direction;

    // Traffic Light Array
    int traffic_light_array[5][4] = {{0, 1, 0, 0},
                                {1, 0, 1, 0},
                                {0, 1, 0, 0},
                                {1, 0, 1, 0},
                                {0, 1, 0, 0}};

    // Car Location Array
    int car_location_array[10][2] = {{0, 0},
                                {1, 0},
                                {2, 0},
                                {3, 0},
                                {4, 0},
                                {5, 0},
                                {6, 0},
                                {7, 0},
                                {8, 0},
                                {9, 0}};

    // Direction Array
    int direction_array[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Traffic Light Timer
    int timer = 0;

    // Simulation Loop
    while (1)
    {
        // Display Traffic Lights
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 4; j++)
            {
                if (traffic_light_array[i][j] == 1)
                {
                    printf("Traffic Light %d is Red\n", (i + 1) * 4 + j + 1);
                }
                else
                {
                    printf("Traffic Light %d is Green\n", (i + 1) * 4 + j + 1);
                }
            }
        }

        // Move Cars
        for (k = 0; k < 10; k++)
        {
            switch (direction_array[k])
            {
                case 1:
                    car_location_array[k][0]++;
                    break;
                case 2:
                    car_location_array[k][0]--;
                    break;
                case 3:
                    car_location_array[k][1]++;
                    break;
                case 4:
                    car_location_array[k][1]--;
                    break;
            }

            // Wrap Cars around the track
            if (car_location_array[k][0] == 10)
            {
                car_location_array[k][0] = 0;
            }
            if (car_location_array[k][0] == -1)
            {
                car_location_array[k][0] = 9;
            }
            if (car_location_array[k][1] == 5)
            {
                car_location_array[k][1] = 0;
            }
            if (car_location_array[k][1] == -1)
            {
                car_location_array[k][1] = 4;
            }
        }

        // Increment Traffic Light Timer
        timer++;

        // If the timer reaches the end of the cycle, reset it
        if (timer == 10)
        {
            timer = 0;
        }

        // Pause for a while
        sleep(1);
    }

    return 0;
}