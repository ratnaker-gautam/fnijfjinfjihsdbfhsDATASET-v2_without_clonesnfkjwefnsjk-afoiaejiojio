//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_LANES 4
#define NUM_CARS 50
#define MAX_SPEED 100
#define MIN_SPEED 10

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int direction;
} Car;

Car cars[NUM_CARS];

void initCars() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].direction = rand() % 2;
    }
}

void printCars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Road %d, Lane %d, Speed %d, Direction %d\n", i, cars[i].road, cars[i].lane, cars[i].speed, cars[i].direction);
    }
}

void updateCars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].direction == 0) {
            if (cars[i].speed < MAX_SPEED) {
                cars[i].speed++;
            }
        } else {
            if (cars[i].speed > MIN_SPEED) {
                cars[i].speed--;
            }
        }
        if (cars[i].speed == 0) {
            if (cars[i].direction == 0) {
                cars[i].direction = 1;
            } else {
                cars[i].direction = 0;
            }
        }
    }
}

int main() {
    int i;
    initCars();
    while (1) {
        printCars();
        updateCars();
        sleep(1);
    }
    return 0;
}