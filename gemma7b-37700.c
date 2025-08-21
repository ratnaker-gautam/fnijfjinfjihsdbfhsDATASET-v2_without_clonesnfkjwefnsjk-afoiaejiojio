//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct RemoteControlVehicle
{
    int x;
    int y;
    int direction;
    int speed;
} RemoteControlVehicle;

RemoteControlVehicle vehicle;

void updateVehiclePosition()
{
    int dx = vehicle.speed * cos(vehicle.direction * 0.01745329);
    int dy = vehicle.speed * sin(vehicle.direction * 0.01745329);
    vehicle.x += dx;
    vehicle.y += dy;
}

void turnVehicle(int direction)
{
    vehicle.direction = direction;
}

void accelerate(int speed)
{
    vehicle.speed = speed;
}

void main()
{
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;

    while (1)
    {
        int command = getchar();

        switch (command)
        {
            case 'w':
                accelerate(MAX_SPEED);
                updateVehiclePosition();
                break;
            case 'a':
                turnVehicle(-MAX_ROTATION);
                updateVehiclePosition();
                break;
            case 's':
                accelerate(-MAX_SPEED);
                updateVehiclePosition();
                break;
            case 'd':
                turnVehicle(MAX_ROTATION);
                updateVehiclePosition();
                break;
            case 'q':
                exit(0);
                break;
        }

        printf("x: %d, y: %d, direction: %d, speed: %d\n", vehicle.x, vehicle.y, vehicle.direction, vehicle.speed);
    }
}