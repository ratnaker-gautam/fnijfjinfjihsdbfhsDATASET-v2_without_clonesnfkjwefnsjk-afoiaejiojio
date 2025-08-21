//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 10

typedef struct Car {
    int lane;
    int position;
    int speed;
    int direction;
} Car;

Car cars[NUM_CARS];

void initializeCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].position = rand() % 1000;
        cars[i].speed = rand() % 10;
        cars[i].direction = rand() % 2;
    }
}

void simulateTrafficFlow() {
    time_t t = time(NULL);
    int time = 0;

    while (time < 10) {
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed * time;

            if (cars[i].direction == 0) {
                if (cars[i].lane == 0) {
                    cars[i].direction = 1;
                } else {
                    cars[i].lane--;
                }
            } else {
                if (cars[i].lane == NUM_LANE - 1) {
                    cars[i].direction = 0;
                } else {
                    cars[i].lane++;
                }
            }
        }

        time++;
        sleep(1);
    }

    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d position: %d\n", i, cars[i].position);
    }
}

int main() {
    initializeCars();
    simulateTrafficFlow();

    return 0;
}