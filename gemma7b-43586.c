//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Vehicle
{
    int x, y;
    int direction;
    int speed;
} Vehicle;

void moveVehicle(Vehicle *vehicle)
{
    switch (vehicle->direction)
    {
        case 0:
            vehicle->x++;
            break;
        case 1:
            vehicle->y++;
            break;
        case 2:
            vehicle->x--;
            break;
        case 3:
            vehicle->y--;
            break;
    }

    vehicle->speed--;

    if (vehicle->speed <= 0)
    {
        vehicle->direction = (vehicle->direction + 1) % 4;
        vehicle->speed = MAX_SPEED;
    }
}

int main()
{
    Vehicle vehicle;

    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = MAX_SPEED;

    while (1)
    {
        moveVehicle(&vehicle);

        printf("Position: (%d, %d)\n", vehicle.x, vehicle.y);
        printf("Direction: %d\n", vehicle.direction);
        printf("Speed: %d\n", vehicle.speed);

        sleep(1);
    }

    return 0;
}