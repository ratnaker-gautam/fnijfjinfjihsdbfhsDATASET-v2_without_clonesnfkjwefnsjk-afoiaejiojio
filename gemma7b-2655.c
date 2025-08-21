//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, k, n, m, traffic_light_status = 0, vehicles_in_intersection = 0, vehicles_waiting_at_intersection = 0;
    char road_map[5][5] = {{'A', 'A', 'S', 'A', 'A'}, {'A', 'L', 'L', 'L', 'A'}, {'A', 'L', 'R', 'R', 'A'}, {'A', 'L', 'R', 'R', 'A'}, {'A', 'A', 'A', 'A', 'A'}};

    // Initialize the traffic light
    traffic_light_status = 0;

    // Simulate traffic flow for 10 minutes
    for (k = 0; k < 600; k++)
    {
        // Calculate the number of vehicles at the intersection
        vehicles_in_intersection = 0;
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 5; j++)
            {
                if (road_map[i][j] == 'V')
                {
                    vehicles_in_intersection++;
                }
            }
        }

        // Check if the traffic light is red and there are vehicles waiting at the intersection
        if (traffic_light_status == 2 && vehicles_waiting_at_intersection > 0)
        {
            // Simulate vehicle movement
            for (i = 0; i < 5; i++)
            {
                for (j = 0; j < 5; j++)
                {
                    if (road_map[i][j] == 'W')
                    {
                        road_map[i][j] = 'M';
                    }
                }
            }

            // Reset the number of vehicles waiting at the intersection
            vehicles_waiting_at_intersection = 0;
        }

        // Calculate the number of vehicles waiting at the intersection
        vehicles_waiting_at_intersection = 0;
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 5; j++)
            {
                if (road_map[i][j] == 'W')
                {
                    vehicles_waiting_at_intersection++;
                }
            }
        }

        // Increment the traffic light status if necessary
        if (vehicles_waiting_at_intersection > 0)
        {
            traffic_light_status++;
            if (traffic_light_status == 3)
            {
                traffic_light_status = 0;
            }
        }

        // Print the road map
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 5; j++)
            {
                printf("%c ", road_map[i][j]);
            }
            printf("\n");
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}