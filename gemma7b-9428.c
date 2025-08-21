//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 20

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void update_traffic_flow(void)
{
    int i;
    for (i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 1:
                cars[i].position++;
                break;
            case -1:
                cars[i].position--;
                break;
        }
    }
}

void draw_traffic_flow(void)
{
    int i;
    for (i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 1:
                printf("-> ");
                break;
            case -1:
                printf("<- ");
                break;
        }
    }
    printf("\n");
}

int main(void)
{
    int i;
    srand(time(NULL));

    for (i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % 100;
        cars[i].direction = rand() % 2 - 1;
        cars[i].speed = rand() % 5 + 1;
    }

    while (1)
    {
        update_traffic_flow();
        draw_traffic_flow();
        sleep(cars[0].speed);
    }

    return 0;
}