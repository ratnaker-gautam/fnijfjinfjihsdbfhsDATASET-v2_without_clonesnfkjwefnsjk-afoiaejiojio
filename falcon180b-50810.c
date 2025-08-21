//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define NUM_DRONES 5

int main() {

    // Initialize drone data
    struct drone {
        int id;
        float x, y, z;
        float vx, vy, vz;
    } drones[NUM_DRONES];

    // Initialize random drone IDs
    for (int i = 0; i < NUM_DRONES; i++) {
        drones[i].id = rand() % 1000;
    }

    // Initialize random drone positions
    for (int i = 0; i < NUM_DRONES; i++) {
        drones[i].x = rand() % 1000;
        drones[i].y = rand() % 1000;
        drones[i].z = rand() % 1000;
    }

    // Initialize random drone velocities
    for (int i = 0; i < NUM_DRONES; i++) {
        drones[i].vx = rand() % 100;
        drones[i].vy = rand() % 100;
        drones[i].vz = rand() % 100;
    }

    // Initialize drone colors
    char colors[NUM_DRONES][7] = {"red", "blue", "green", "yellow", "purple"};

    // Print drone data
    printf("Drone IDs:\n");
    for (int i = 0; i < NUM_DRONES; i++) {
        printf("%d ", drones[i].id);
    }

    printf("\nDrone positions:\n");
    for (int i = 0; i < NUM_DRONES; i++) {
        printf("(%d, %d, %d)\n", drones[i].x, drones[i].y, drones[i].z);
    }

    printf("\nDrone velocities:\n");
    for (int i = 0; i < NUM_DRONES; i++) {
        printf("(%d, %d, %d)\n", drones[i].vx, drones[i].vy, drones[i].vz);
    }

    // Update drone positions based on velocities
    for (int i = 0; i < NUM_DRONES; i++) {
        drones[i].x += drones[i].vx;
        drones[i].y += drones[i].vy;
        drones[i].z += drones[i].vz;
    }

    // Print updated drone positions
    printf("\nUpdated drone positions:\n");
    for (int i = 0; i < NUM_DRONES; i++) {
        printf("(%d, %d, %d)\n", drones[i].x, drones[i].y, drones[i].z);
    }

    return 0;
}