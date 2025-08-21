//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STEPS 1000

typedef struct {
    int x, y, z;
} Point3D;

int main() {
    Point3D ship;
    ship.x = ship.y = ship.z = 0;
    Point3D destination;
    destination.x = 1000;
    destination.y = 1000;
    destination.z = 1000;

    int steps = 0;

    while (steps < MAX_STEPS) {
        double dx, dy, dz;
        dx = destination.x - ship.x;
        dy = destination.y - ship.y;
        dz = destination.z - ship.z;

        double distance = sqrt(dx*dx + dy*dy + dz*dz);

        if (distance < 0.1) {
            printf("You have reached the destination.\n");
            break;
        }

        if (fabs(dx) > fabs(dy) && fabs(dx) > fabs(dz)) {
            ship.x += 1;
        } else if (fabs(dy) > fabs(dz)) {
            ship.y += 1;
        } else {
            ship.z += 1;
        }

        steps++;
    }

    if (steps >= MAX_STEPS) {
        printf("You have exceeded the maximum steps.\n");
    }

    return 0;
}