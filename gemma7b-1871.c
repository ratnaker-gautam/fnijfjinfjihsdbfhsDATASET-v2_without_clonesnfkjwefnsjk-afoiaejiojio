//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, j, k, traffic_light_status = 0, car_position = 0, car_speed = 1;
    char road[10][10] = {{'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'G', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'R', 'A'},
                              {'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A'}};

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%c ", road[i][j]);
        }
        printf("\n");
    }

    while (1)
    {
        if (traffic_light_status == 0)
        {
            road[car_position][car_position] = 'G';
            car_position++;
            if (car_position == 9)
            {
                car_position = 0;
            }
            traffic_light_status = 1;
        }
        else if (traffic_light_status == 1)
        {
            road[car_position][car_position] = 'R';
            car_speed++;
            if (car_speed == 3)
            {
                car_speed = 1;
            }
            traffic_light_status = 2;
        }
        else if (traffic_light_status == 2)
        {
            road[car_position][car_position] = 'A';
            car_position--;
            if (car_position == -1)
            {
                car_position = 9;
            }
            traffic_light_status = 0;
        }

        for (i = 0; i < 10; i++)
        {
            for (j = 0; j < 10; j++)
            {
                printf("%c ", road[i][j]);
            }
            printf("\n");
        }

        sleep(1);
    }

    return 0;
}