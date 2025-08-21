//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle
{
    int x;
    int y;
    int heading;
    int speed;
} Vehicle;

Vehicle vehicle;

void update_vehicle(void)
{
    int throttle = rand() % MAX_SPEED;
    int steering = rand() % MAX_ROTATION;

    vehicle.x += throttle * cos(vehicle.heading) * 0.1;
    vehicle.y += throttle * sin(vehicle.heading) * 0.1;

    vehicle.heading += steering * 0.1;

    if (vehicle.heading > MAX_ROTATION)
    {
        vehicle.heading = MAX_ROTATION;
    }
    if (vehicle.heading < 0)
    {
        vehicle.heading = 0;
    }

    vehicle.speed = throttle;
}

int main(void)
{
    srand(time(NULL));

    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.heading = 0;
    vehicle.speed = 0;

    while (1)
    {
        update_vehicle();

        printf("x: %d, y: %d, heading: %d, speed: %d\n", vehicle.x, vehicle.y, vehicle.heading, vehicle.speed);

        sleep(1);
    }

    return 0;
}