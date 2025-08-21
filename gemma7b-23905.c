//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surprised
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAX_SPEED 10

typedef struct Vehicle {
    int x, y;
    int direction;
    int speed;
} Vehicle;

void moveVehicle(Vehicle *vehicle) {
    switch (vehicle->direction) {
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

    vehicle->speed++;

    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    }
}

int main() {
    Vehicle vehicle;
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;

    srand(time(NULL));

    while (1) {
        moveVehicle(&vehicle);

        printf("X: %d, Y: %d, Speed: %d\n", vehicle.x, vehicle.y, vehicle.speed);

        if (vehicle.speed == MAX_SPEED) {
            sleep(rand() % 2);
        }
    }

    return 0;
}