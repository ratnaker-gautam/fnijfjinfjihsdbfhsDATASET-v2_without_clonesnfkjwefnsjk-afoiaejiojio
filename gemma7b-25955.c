//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle
{
    int x, y, direction, speed, rotation;
} Vehicle;

Vehicle vehicle;

void update_vehicle(void)
{
    switch (vehicle.direction)
    {
        case 0:
            vehicle.x++;
            break;
        case 1:
            vehicle.y++;
            break;
        case 2:
            vehicle.x--;
            break;
        case 3:
            vehicle.y--;
            break;
    }

    vehicle.rotation++;
    if (vehicle.rotation >= MAX_ROTATION)
    {
        vehicle.rotation = 0;
    }
}

int main(void)
{
    srand(time(NULL));

    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = MAX_SPEED;
    vehicle.rotation = 0;

    while (1)
    {
        update_vehicle();

        printf("Position: (%d, %d)\n", vehicle.x, vehicle.y);
        printf("Rotation: %d\n", vehicle.rotation);

        sleep(1);
    }

    return 0;
}