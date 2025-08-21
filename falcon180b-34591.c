//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DRONES 10

typedef struct {
    char name[20];
    int x;
    int y;
    int z;
} Drone;

Drone drones[MAX_DRONES];
int num_drones = 0;

void add_drone(char* name) {
    if (num_drones >= MAX_DRONES) {
        printf("Error: Maximum number of drones reached.\n");
        return;
    }
    strcpy(drones[num_drones].name, name);
    num_drones++;
}

void move_drone(int index, int dx, int dy, int dz) {
    if (index < 0 || index >= num_drones) {
        printf("Error: Invalid drone index.\n");
        return;
    }
    drones[index].x += dx;
    drones[index].y += dy;
    drones[index].z += dz;
}

void print_drones() {
    printf("Drones:\n");
    for (int i = 0; i < num_drones; i++) {
        printf("%s: (%d, %d, %d)\n", drones[i].name, drones[i].x, drones[i].y, drones[i].z);
    }
}

int main() {
    add_drone("Drone 1");
    add_drone("Drone 2");
    add_drone("Drone 3");

    move_drone(0, 10, 20, 30);
    move_drone(1, -5, -10, -15);
    move_drone(2, 0, 0, 50);

    print_drones();

    return 0;
}