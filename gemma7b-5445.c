//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SPEED 10
#define TURN_RADIUS 5

typedef struct Vehicle
{
    int x, y;
    int direction;
    int speed;
} Vehicle;

Vehicle vehicle;

void move_vehicle(int direction, int speed)
{
    switch (direction)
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

    vehicle.speed = speed;
}

void turn_vehicle(int direction)
{
    switch (direction)
    {
        case 0:
            vehicle.direction = 0;
            break;
        case 1:
            vehicle.direction = 1;
            break;
        case 2:
            vehicle.direction = 2;
            break;
        case 3:
            vehicle.direction = 3;
            break;
    }
}

int main()
{
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;

    move_vehicle(0, 5);
    move_vehicle(1, 3);
    turn_vehicle(2);
    move_vehicle(2, 2);
    move_vehicle(3, 4);
    turn_vehicle(0);

    printf("x: %d, y: %d, direction: %d, speed: %d\n", vehicle.x, vehicle.y, vehicle.direction, vehicle.speed);

    return 0;
}