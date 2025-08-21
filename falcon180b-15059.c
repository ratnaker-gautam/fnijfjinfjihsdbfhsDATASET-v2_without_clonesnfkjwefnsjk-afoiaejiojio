//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DRONES 10

typedef struct {
    char name[30];
    int x, y, z;
    int speed;
    int battery;
} Drone;

void initDrone(Drone* d, char* name) {
    strcpy(d->name, name);
    d->x = 0;
    d->y = 0;
    d->z = 0;
    d->speed = 0;
    d->battery = 100;
}

void moveDrone(Drone* d, int dx, int dy, int dz) {
    d->x += dx;
    d->y += dy;
    d->z += dz;
}

void printDroneInfo(Drone* d) {
    printf("Name: %s\n", d->name);
    printf("Position: (%d, %d, %d)\n", d->x, d->y, d->z);
    printf("Speed: %d\n", d->speed);
    printf("Battery: %d%%\n", d->battery);
}

int main() {
    Drone drones[MAX_DRONES];

    // Initialize all drones
    for (int i = 0; i < MAX_DRONES; i++) {
        char name[30] = {0};
        sprintf(name, "Drone %d", i + 1);
        initDrone(&drones[i], name);
    }

    // Move drones
    moveDrone(&drones[0], 10, 0, 0);
    moveDrone(&drones[1], 0, 10, 0);
    moveDrone(&drones[2], -10, 0, 0);
    moveDrone(&drones[3], 0, -10, 0);

    // Print drone info
    for (int i = 0; i < MAX_DRONES; i++) {
        printDroneInfo(&drones[i]);
    }

    return 0;
}