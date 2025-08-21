//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_Vehicles 10

typedef struct Vehicle
{
    int position;
    int direction;
    int speed;
} Vehicle;

void update_vehicles(Vehicle *vehicles)
{
    for (int i = 0; i < MAX_Vehicles; i++)
    {
        switch (vehicles[i].direction)
        {
            case 0:
                vehicles[i].position++;
                break;
            case 1:
                vehicles[i].position--;
                break;
            case 2:
                vehicles[i].position++;
                vehicles[i].direction = 0;
                break;
            case 3:
                vehicles[i].position--;
                vehicles[i].direction = 1;
                break;
        }

        if (vehicles[i].position > 10)
        {
            vehicles[i].direction = 2;
        }
        if (vehicles[i].position < 0)
        {
            vehicles[i].direction = 3;
        }
    }
}

int main()
{
    Vehicle vehicles[MAX_Vehicles];

    for (int i = 0; i < MAX_Vehicles; i++)
    {
        vehicles[i].position = rand() % 11;
        vehicles[i].direction = rand() % 4;
        vehicles[i].speed = rand() % 5 + 1;
    }

    update_vehicles(vehicles);

    for (int i = 0; i < MAX_Vehicles; i++)
    {
        printf("Vehicle %d: position %d, direction %d, speed %d\n", i, vehicles[i].position, vehicles[i].direction, vehicles[i].speed);
    }

    return 0;
}