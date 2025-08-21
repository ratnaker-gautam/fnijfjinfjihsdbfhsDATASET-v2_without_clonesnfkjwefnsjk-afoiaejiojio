//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: funny
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int x = rand() % 100, y = rand() % 100, z = 0;
    int maxX = 100, maxY = 100, maxZ = 100;
    int minX = 0, minY = 0, minZ = 0;

    printf("Your current location:\n");
    printf("x: %d\n", x);
    printf("y: %d\n", y);
    printf("z: %d\n", z);

    printf("Maximum distance in x direction: %d\n", maxX);
    printf("Maximum distance in y direction: %d\n", maxY);
    printf("Maximum distance in z direction: %d\n", maxZ);

    printf("Minimum distance in x direction: %d\n", minX);
    printf("Minimum distance in y direction: %d\n", minY);
    printf("Minimum distance in z direction: %d\n", minZ);

    int targetX = rand() % (maxX - minX) + minX;
    int targetY = rand() % (maxY - minY) + minY;
    int targetZ = rand() % (maxZ - minZ) + minZ;

    printf("Your target location:\n");
    printf("x: %d\n", targetX);
    printf("y: %d\n", targetY);
    printf("z: %d\n", targetZ);

    printf("Calculating the route...\n");

    int dx = targetX - x;
    int dy = targetY - y;
    int dz = targetZ - z;

    int distance = sqrt(dx*dx + dy*dy + dz*dz);

    if (distance > 0) {
        printf("Your GPS navigation simulation suggests you take the following route:\n");
        printf("1. Move %d units in the x direction\n", dx);
        printf("2. Move %d units in the y direction\n", dy);
        printf("3. Move %d units in the z direction\n", dz);
        printf("4. Repeat steps 1-3 until you reach your target location\n");
        printf("5. Congratulations! You have successfully navigated your way to your destination!\n");
    } else {
        printf("Your GPS navigation simulation suggests you take the following route:\n");
        printf("1. Move %d units in the x direction\n", dx);
        printf("2. Move %d units in the y direction\n", dy);
        printf("3. Move %d units in the z direction\n", dz);
        printf("4. Repeat steps 1-3 until you reach your target location\n");
        printf("5. Congratulations! You have successfully navigated your way to your destination!\n");
    }

    return 0;
}