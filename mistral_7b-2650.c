//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORWARD 1
#define REVERSE -1
#define LEFT 2
#define RIGHT 3

typedef struct {
    int x, y;
} position;

void moveVehicle(position *vehicle, int direction) {
    switch (direction) {
        case FORWARD:
            vehicle->y++;
            break;
        case REVERSE:
            vehicle->y--;
            break;
        case LEFT:
            vehicle->x--;
            break;
        case RIGHT:
            vehicle->x++;
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    position vehicle = {0, 0};
    int direction;

    printf("Remote Control Vehicle Simulation\n");
    printf("Initial position: (%d, %d)\n", vehicle.x, vehicle.y);

    while (1) {
        direction = rand() % 5;
        moveVehicle(&vehicle, direction);
        printf("New position: (%d, %d)\n", vehicle.x, vehicle.y);
        printf("Direction: %d\n", direction);
        sleep(1);
    }

    return 0;
}