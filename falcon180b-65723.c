//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_LANES 4
#define NUM_CARS 20
#define CAR_SPEED 1
#define GREEN_LIGHT 1
#define RED_LIGHT 0

int roads[NUM_ROADS][NUM_LANES];
int lights[NUM_ROADS];

void init() {
    for (int i = 0; i < NUM_ROADS; i++) {
        for (int j = 0; j < NUM_LANES; j++) {
            roads[i][j] = 0;
        }
        lights[i] = RED_LIGHT;
    }
}

void car_move(int car_id) {
    int road = rand() % NUM_ROADS;
    int lane = (rand() % NUM_LANES);
    while (roads[road][lane] == 1) {
        road = rand() % NUM_ROADS;
        lane = (rand() % NUM_LANES);
    }
    roads[road][lane] = 1;
    printf("Car %d is moving on road %d lane %d\n", car_id, road, lane);
}

void light_change(int road) {
    if (lights[road] == GREEN_LIGHT) {
        lights[road] = RED_LIGHT;
        printf("Light on road %d changed to red\n", road);
    } else {
        lights[road] = GREEN_LIGHT;
        printf("Light on road %d changed to green\n", road);
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        for (int i = 0; i < NUM_ROADS; i++) {
            if (lights[i] == GREEN_LIGHT) {
                for (int j = 0; j < NUM_LANES; j++) {
                    roads[i][j] = 0;
                }
            }
        }

        for (int i = 0; i < NUM_CARS; i++) {
            car_move(i);
        }

        for (int i = 0; i < NUM_ROADS; i++) {
            light_change(i);
        }
    }

    return 0;
}