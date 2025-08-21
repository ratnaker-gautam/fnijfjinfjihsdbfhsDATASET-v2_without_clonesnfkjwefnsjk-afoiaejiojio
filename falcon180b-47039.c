//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define DRONE_SPEED 10
#define DRONE_RADIUS 100
#define DRONE_MAX_HEIGHT 50
#define DRONE_MIN_HEIGHT 5

typedef struct {
    int x;
    int y;
    int z;
} DronePosition;

void initDrone() {
    printf("Initializing drone...\n");
    sleep(2);
    printf("Drone initialized.\n");
}

void moveDrone(DronePosition *position, int direction) {
    if (direction == 1) {
        if (position->z > DRONE_MIN_HEIGHT) {
            position->z--;
        }
    } else if (direction == 2) {
        if (position->z < DRONE_MAX_HEIGHT) {
            position->z++;
        }
    } else if (direction == 3) {
        if (position->x > DRONE_RADIUS) {
            position->x--;
        }
    } else if (direction == 4) {
        if (position->x < -DRONE_RADIUS) {
            position->x++;
        }
    } else if (direction == 5) {
        if (position->y > DRONE_RADIUS) {
            position->y--;
        }
    } else if (direction == 6) {
        if (position->y < -DRONE_RADIUS) {
            position->y++;
        }
    }
}

void printDronePosition(DronePosition *position) {
    printf("Drone position: x=%d, y=%d, z=%d\n", position->x, position->y, position->z);
}

int main() {
    initDrone();
    DronePosition dronePosition = {0, 0, 0};

    while (1) {
        moveDrone(&dronePosition, 1);
        printDronePosition(&dronePosition);
        usleep(1000000 / DRONE_SPEED);
    }

    return 0;
}