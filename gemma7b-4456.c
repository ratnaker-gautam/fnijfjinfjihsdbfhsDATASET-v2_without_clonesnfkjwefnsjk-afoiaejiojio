//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_LANES 3
#define NUM_CARS 10

typedef struct Car {
    int position;
    int lane;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(int num_cars) {
    Car cars[num_cars];
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = 0;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    int simulation_time = 1000;
    for (int t = 0; t < simulation_time; t++) {
        for (int i = 0; i < num_cars; i++) {
            cars[i].position += cars[i].speed * t / simulation_time;
            if (cars[i].position >= 100) {
                cars[i].position = 0;
            }
            if (cars[i].direction == 0) {
                cars[i].lane = (cars[i].lane + 1) % NUM_LANES;
            } else {
                cars[i].lane = (cars[i].lane - 1) % NUM_LANES;
            }
        }

        printf("Time: %d\n", t);
        for (int i = 0; i < num_cars; i++) {
            printf("Car %d: Lane %d, Position %d\n", i, cars[i].lane, cars[i].position);
        }
        printf("\n");
    }
}

int main() {
    simulateTrafficFlow(NUM_CARS);

    return 0;
}