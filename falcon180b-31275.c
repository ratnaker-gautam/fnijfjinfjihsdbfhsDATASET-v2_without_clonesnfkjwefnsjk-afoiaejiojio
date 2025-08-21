//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 3
#define NUM_CARS 200
#define WAIT_TIME 100

struct car {
    int id;
    int pos;
    int speed;
    int wait_time;
};

struct road {
    int cars[NUM_LANES];
    int wait_time[NUM_LANES];
};

void init_cars(struct car *cars) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].pos = 0;
        cars[i].speed = rand() % 10 + 1;
        cars[i].wait_time = WAIT_TIME;
    }
}

void init_roads(struct road *roads) {
    int i, j;
    for (i = 0; i < NUM_ROADS; i++) {
        for (j = 0; j < NUM_LANES; j++) {
            roads[i].cars[j] = 0;
            roads[i].wait_time[j] = 0;
        }
    }
}

void move_cars(struct car *cars, struct road *roads) {
    int i, j;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].wait_time > 0) {
            cars[i].wait_time--;
        } else {
            int lane = rand() % NUM_LANES;
            int speed = cars[i].speed;
            int pos = cars[i].pos;
            while (pos < roads[lane].cars[speed]) {
                pos++;
            }
            roads[lane].cars[speed] = pos;
            cars[i].pos = pos;
        }
    }
}

void print_roads(struct road *roads) {
    int i, j;
    for (i = 0; i < NUM_ROADS; i++) {
        for (j = 0; j < NUM_LANES; j++) {
            printf("%3d", roads[i].cars[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    struct car cars[NUM_CARS];
    init_cars(cars);
    struct road roads[NUM_ROADS];
    init_roads(roads);
    int i;
    for (i = 0; i < 1000; i++) {
        move_cars(cars, roads);
        print_roads(roads);
        printf("\n");
    }
    return 0;
}