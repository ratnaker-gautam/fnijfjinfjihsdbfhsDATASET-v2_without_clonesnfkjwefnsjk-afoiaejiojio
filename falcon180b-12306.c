//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define NUM_LIGHTS 20

int road_status[NUM_ROADS];
int car_status[NUM_CARS];
int light_status[NUM_LIGHTS];

void init_simulation() {
    for (int i = 0; i < NUM_ROADS; i++) {
        road_status[i] = 0;
    }
    for (int i = 0; i < NUM_CARS; i++) {
        car_status[i] = 0;
    }
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_status[i] = 0;
    }
}

void update_simulation() {
    for (int i = 0; i < NUM_ROADS; i++) {
        if (road_status[i] == 0) {
            for (int j = 0; j < NUM_CARS; j++) {
                if (car_status[j] == i) {
                    road_status[i] = 1;
                    car_status[j] = -1;
                }
            }
        }
    }
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_status[i] == 0) {
            light_status[i] = 1;
        } else {
            light_status[i] = 0;
        }
    }
}

void print_simulation() {
    for (int i = 0; i < NUM_ROADS; i++) {
        if (road_status[i] == 1) {
            printf("Road %d is busy\n", i);
        }
    }
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_status[i] == 1) {
            printf("Light %d is green\n", i);
        }
    }
}

int main() {
    srand(time(NULL));
    init_simulation();
    for (int i = 0; i < NUM_CARS; i++) {
        int road = rand() % NUM_ROADS;
        car_status[i] = road;
    }
    while (1) {
        update_simulation();
        print_simulation();
    }
    return 0;
}