//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 50
#define MAX_SPEED 100
#define INITIAL_DELAY 2

typedef struct {
    int road;
    int speed;
    int delay;
} Car;

int roads[NUM_ROADS];
Car cars[NUM_CARS];

void init() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_ROADS; i++) {
        roads[i] = rand() % MAX_SPEED + 1;
    }

    for (i = 0; i < NUM_CARS; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].delay = INITIAL_DELAY;
    }
}

void update() {
    int i;

    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].delay > 0) {
            cars[i].delay--;
        } else {
            int new_road = rand() % NUM_ROADS;

            while (new_road == cars[i].road) {
                new_road = rand() % NUM_ROADS;
            }

            cars[i].road = new_road;
            cars[i].delay = INITIAL_DELAY;
        }

        int target_speed = roads[cars[i].road];

        if (cars[i].speed < target_speed) {
            cars[i].speed++;
        } else if (cars[i].speed > target_speed) {
            cars[i].speed--;
        }
    }
}

void print() {
    int i;

    for (i = 0; i < NUM_ROADS; i++) {
        printf("Road %d: %d\n", i, roads[i]);
    }

    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Road %d, Speed %d\n", i, cars[i].road, cars[i].speed);
    }
}

int main() {
    init();

    int num_steps = 100;

    for (int i = 0; i < num_steps; i++) {
        update();
        print();
        usleep(100000); // 100ms
    }

    return 0;
}