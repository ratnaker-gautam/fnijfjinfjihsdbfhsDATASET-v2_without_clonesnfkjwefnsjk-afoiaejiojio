//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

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

int main()
{
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;

    srand(time(NULL));

    while (1)
    {
        move_vehicle(rand() % 4, rand() % MAX_SPEED);

        printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);

        sleep(1);
    }
}