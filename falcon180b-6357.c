//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_LIGHTS 10

int roads[MAX_ROADS];
int cars[MAX_CARS];
int lights[MAX_LIGHTS];

void init() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = 0;
    }
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i] = 0;
    }
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i] = 0;
    }
}

void add_car(int road, int car) {
    cars[car] = road;
    roads[road]++;
}

void remove_car(int road, int car) {
    roads[road]--;
    cars[car] = 0;
}

void change_light(int light, int state) {
    lights[light] = state;
}

int main() {
    init();

    // Add some cars
    add_car(0, 1);
    add_car(1, 2);
    add_car(2, 3);

    // Change some lights
    change_light(0, 1);
    change_light(1, 0);
    change_light(2, 1);

    // Simulate traffic flow
    int current_time = 0;
    while (1) {
        printf("Current time: %d\n", current_time);
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roads[i] > 0) {
                printf("Road %d has %d cars\n", i, roads[i]);
            }
        }
        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (lights[i] == 1) {
                printf("Light %d is green\n", i);
            } else {
                printf("Light %d is red\n", i);
            }
        }
        current_time++;
        if (current_time == 10) {
            break;
        }
    }

    return 0;
}