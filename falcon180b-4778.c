//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_LANES 3
#define NUM_CARS 50
#define NUM_CYCLES 100

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int distance;
} Car;

Car cars[NUM_CARS];
int roads[NUM_ROADS];
int lanes[NUM_ROADS][NUM_LANES];

void init() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_ROADS; i++) {
        roads[i] = rand() % 100 + 1; // road length in meters
    }

    for (i = 0; i < NUM_ROADS; i++) {
        for (j = 0; j < NUM_LANES; j++) {
            lanes[i][j] = rand() % 100 + 1; // lane length in meters
        }
    }

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % 11 + 10; // speed in km/h
        cars[i].distance = 0;
    }
}

void print_car(int id) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].id == id) {
            printf("Car %d is on road %d, lane %d, traveling at %d km/h, and has covered %d meters.\n", cars[i].id, cars[i].road, cars[i].lane, cars[i].speed, cars[i].distance);
            return;
        }
    }
    printf("Car %d not found.\n", id);
}

void move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].distance < roads[cars[i].road]) {
            cars[i].distance += cars[i].speed;
        } else {
            cars[i].distance = 0;
            cars[i].road = rand() % NUM_ROADS;
            cars[i].lane = rand() % NUM_LANES;
        }
    }
}

int main() {
    int i, j;

    init();

    for (i = 0; i < NUM_CYCLES; i++) {
        printf("Cycle %d:\n", i + 1);
        for (j = 0; j < NUM_CARS; j++) {
            print_car(j + 1);
        }
        move_cars();
    }

    return 0;
}