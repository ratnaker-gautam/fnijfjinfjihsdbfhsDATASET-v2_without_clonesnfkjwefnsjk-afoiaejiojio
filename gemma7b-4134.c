//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle {
    int x, y;
    int direction;
    int speed;
} Vehicle;

Vehicle vehicle;

void move_vehicle() {
    switch (vehicle.direction) {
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

    vehicle.speed++;
    if (vehicle.speed > MAX_SPEED) {
        vehicle.speed = MAX_SPEED;
    }
}

void rotate_vehicle() {
    vehicle.direction++;
    if (vehicle.direction > MAX_ROTATION) {
        vehicle.direction = MAX_ROTATION;
    }
}

int main() {
    srand(time(NULL));

    vehicle.x = rand() % 10;
    vehicle.y = rand() % 10;
    vehicle.direction = rand() % 4;
    vehicle.speed = 0;

    while (1) {
        move_vehicle();
        rotate_vehicle();

        printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);
        printf("Vehicle direction: %d\n", vehicle.direction);
        printf("Vehicle speed: %d\n", vehicle.speed);

        sleep(1);
    }

    return 0;
}