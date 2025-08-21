//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_DRONES 10

typedef struct drone {
    int id;
    int x;
    int y;
    int z;
    int direction;
} Drone;

Drone drones[MAX_DRONES];
int numDrones = 0;

void initDrone(Drone *drone, int id, int x, int y, int z, int direction) {
    drone->id = id;
    drone->x = x;
    drone->y = y;
    drone->z = z;
    drone->direction = direction;
}

void moveDrone(Drone *drone, int dx, int dy, int dz) {
    drone->x += dx;
    drone->y += dy;
    drone->z += dz;
}

void rotateDrone(Drone *drone, int deg) {
    drone->direction += deg;
    drone->direction %= 360;
}

int main() {
    // Initialize drones
    initDrone(&drones[0], 1, 0, 0, 0, 0);
    initDrone(&drones[1], 2, 0, 0, 10, 0);
    initDrone(&drones[2], 3, 10, 10, 0, 0);
    numDrones = 3;

    // Move drones
    moveDrone(&drones[0], 10, 0, 0);
    moveDrone(&drones[1], 0, 10, 0);
    moveDrone(&drones[2], 0, 0, 10);

    // Rotate drones
    rotateDrone(&drones[0], 90);
    rotateDrone(&drones[1], 180);
    rotateDrone(&drones[2], 270);

    // Print drone positions
    for (int i = 0; i < numDrones; i++) {
        printf("Drone %d is at (%d, %d, %d) facing %d degrees.\n", drones[i].id, drones[i].x, drones[i].y, drones[i].z, drones[i].direction);
    }

    return 0;
}