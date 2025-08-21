//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define MAX_DELAY 3

typedef struct {
    int road;
    int delay;
} Car;

int roads[NUM_ROADS];
Car cars[NUM_CARS];

void init() {
    int i;
    for (i = 0; i < NUM_ROADS; i++) {
        roads[i] = 0;
    }
    srand(time(NULL));
    int seed = rand();
    printf("Seed: %d\n", seed);
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].delay = rand() % MAX_DELAY + 1;
    }
}

void moveCars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        roads[cars[i].road]++;
        if (roads[cars[i].road] > MAX_DELAY) {
            printf("Car %d is stuck on road %d\n", i, cars[i].road);
        } else {
            roads[cars[i].road]--;
            cars[i].road = (cars[i].road + 1) % NUM_ROADS;
        }
    }
}

int main() {
    init();
    int i;
    for (i = 0; i < 100; i++) {
        moveCars();
        printf("\n");
    }
    return 0;
}