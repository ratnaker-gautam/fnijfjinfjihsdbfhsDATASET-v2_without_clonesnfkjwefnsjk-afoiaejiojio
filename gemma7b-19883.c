//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Vehicle
{
    int x, y, direction, speed, acceleration, turning;
} Vehicle;

Vehicle vehicle;

void initializeVehicle()
{
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;
    vehicle.acceleration = 0;
    vehicle.turning = 0;
}

void moveVehicle(int direction, int speed)
{
    switch (direction)
    {
        case 0:
            vehicle.x++;
            break;
        case 1:
            vehicle.x--;
            break;
        case 2:
            vehicle.y++;
            break;
        case 3:
            vehicle.y--;
            break;
    }

    vehicle.speed = speed;
}

void turnVehicle(int angle)
{
    vehicle.direction += angle;
    if (vehicle.direction > MAX_TURN)
    {
        vehicle.direction = MAX_TURN;
    }
    else if (vehicle.direction < 0)
    {
        vehicle.direction = 0;
    }
}

int main()
{
    initializeVehicle();

    // Simulate remote control vehicle movement
    moveVehicle(2, 5);
    turnVehicle(30);
    moveVehicle(0, 2);
    turnVehicle(-15);
    moveVehicle(1, 3);

    // Print vehicle's position
    printf("X: %d, Y: %d, Direction: %d, Speed: %d\n", vehicle.x, vehicle.y, vehicle.direction, vehicle.speed);

    return 0;
}