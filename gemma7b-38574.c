//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdlib.h>
#include <stdio.h>

void traffic_light(int *);

int main()
{
    int traffic_light_status = 0;
    int car_position = 0;

    while (1)
    {
        traffic_light( &traffic_light_status );
        car_position = (car_position + 1) % 5;

        switch (traffic_light_status)
        {
            case 0:
                printf("Car position: %d, Traffic light status: Stop\n", car_position);
                break;
            case 1:
                printf("Car position: %d, Traffic light status: Green\n", car_position);
                break;
            case 2:
                printf("Car position: %d, Traffic light status: Yellow\n", car_position);
                break;
        }

        sleep(1);
    }
}

void traffic_light(int *status)
{
    static int timer = 0;

    switch (timer)
    {
        case 0:
            *status = 0;
            timer = 1;
            break;
        case 1:
            *status = 1;
            timer = 2;
            break;
        case 2:
            *status = 2;
            timer = 0;
            break;
    }
}