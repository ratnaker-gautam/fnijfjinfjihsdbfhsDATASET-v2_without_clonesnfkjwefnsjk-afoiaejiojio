//Gemma-7B DATASET v1.0 Category: Drone Remote Control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DRONE_MAX_SPEED 100

typedef struct Drone {
    int x, y, z;
    int speed;
    char direction;
} Drone;

Drone drone;

void initDrone() {
    drone.x = 0;
    drone.y = 0;
    drone.z = 0;
    drone.speed = 0;
    drone.direction = 'N';
}

void moveDrone(char direction, int speed) {
    switch (direction) {
        case 'N':
            drone.x++;
            break;
        case 'S':
            drone.x--;
            break;
        case 'E':
            drone.y++;
            break;
        case 'W':
            drone.y--;
            break;
        default:
            break;
    }

    drone.speed = speed;
    drone.direction = direction;
}

int main() {
    initDrone();

    moveDrone('E', 50);
    moveDrone('N', 25);
    moveDrone('W', 75);
    moveDrone('S', 100);

    printf("Drone position: (%d, %d, %d)\n", drone.x, drone.y, drone.z);

    return 0;
}