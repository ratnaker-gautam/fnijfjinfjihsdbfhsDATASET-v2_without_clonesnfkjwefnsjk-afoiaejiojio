//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DRONES 10
#define MAX_DRONE_SPEED 100
#define MIN_DRONE_SPEED 1

struct drone {
    int id;
    int x;
    int y;
    int speed;
};

void init_drones(struct drone *drones) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_DRONES; i++) {
        drones[i].id = i + 1;
        drones[i].x = rand() % 100;
        drones[i].y = rand() % 100;
        drones[i].speed = rand() % (MAX_DRONE_SPEED - MIN_DRONE_SPEED + 1) + MIN_DRONE_SPEED;
    }
}

void print_drones(struct drone *drones) {
    int i;
    for (i = 0; i < NUM_DRONES; i++) {
        printf("Drone %d: (%d, %d) Speed: %d\n", drones[i].id, drones[i].x, drones[i].y, drones[i].speed);
    }
}

void move_drones(struct drone *drones) {
    int i;
    for (i = 0; i < NUM_DRONES; i++) {
        drones[i].x += drones[i].speed;
        if (drones[i].x >= 100) {
            drones[i].x = 0;
        } else if (drones[i].x < 0) {
            drones[i].x = 99;
        }

        drones[i].y += drones[i].speed;
        if (drones[i].y >= 100) {
            drones[i].y = 0;
        } else if (drones[i].y < 0) {
            drones[i].y = 99;
        }
    }
}

int main() {
    struct drone drones[NUM_DRONES];
    init_drones(drones);

    while (1) {
        system("clear");
        print_drones(drones);
        move_drones(drones);
        usleep(100000);
    }

    return 0;
}