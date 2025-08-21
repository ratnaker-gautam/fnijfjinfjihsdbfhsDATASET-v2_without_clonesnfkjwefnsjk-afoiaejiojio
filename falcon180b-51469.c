//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>
#include <math.h>

#define MAX_DRONES 10
#define MIN_DRONES 1
#define DEFAULT_DRONES 3

typedef struct {
    int id;
    int x;
    int y;
    int z;
    int speed;
    int direction;
} Drone;

Drone drones[MAX_DRONES];
int num_drones = DEFAULT_DRONES;

void init_drones() {
    for (int i = 0; i < num_drones; i++) {
        drones[i].id = i + 1;
        drones[i].x = 0;
        drones[i].y = 0;
        drones[i].z = 0;
        drones[i].speed = 0;
        drones[i].direction = 0;
    }
}

void move_drones() {
    for (int i = 0; i < num_drones; i++) {
        int dx = drones[i].speed * cos(drones[i].direction);
        int dy = drones[i].speed * sin(drones[i].direction);
        drones[i].x += dx;
        drones[i].y += dy;
        if (drones[i].x < 0 || drones[i].x >= 100 || drones[i].y < 0 || drones[i].y >= 100) {
            drones[i].direction = rand() % 360;
        }
    }
}

void draw_drones() {
    for (int i = 0; i < num_drones; i++) {
        int x = drones[i].x * 10 + 50;
        int y = drones[i].y * 10 + 50;
        printf("Drone %d: (%d,%d)\n", drones[i].id, x, y);
    }
}

int main() {
    init_drones();
    while (true) {
        move_drones();
        draw_drones();
        usleep(100000);
    }
    return 0;
}