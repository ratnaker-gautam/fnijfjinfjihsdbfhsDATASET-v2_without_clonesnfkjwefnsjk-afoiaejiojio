//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define MAX_CARS 100
#define TIME_PER_SECOND 100
#define MAX_SPEED 5
#define MIN_SPEED 1

typedef struct {
    int speed;
    int position;
    int direction;
} Car;

void initCars(Car *cars) {
    int i;
    for (i = 0; i < NUM_ROADS; i++) {
        cars[i].speed = 0;
        cars[i].position = 0;
        cars[i].direction = 1;
    }
}

void moveCars(Car *cars, int roadIndex, int time) {
    int i;
    for (i = 0; i < NUM_ROADS; i++) {
        if (i == roadIndex) {
            continue;
        }
        if (cars[i].speed > 0) {
            cars[i].position += cars[i].speed * time;
            if (cars[i].position >= MAX_SPEED) {
                cars[i].speed = MAX_SPEED;
            }
        } else {
            cars[i].position -= cars[i].speed * time;
            if (cars[i].position <= MIN_SPEED) {
                cars[i].speed = MIN_SPEED;
            }
        }
    }
}

int main() {
    Car cars[NUM_ROADS];
    initCars(cars);

    int i;
    for (i = 0; i < NUM_ROADS; i++) {
        if (i % 2 == 0) {
            cars[i].direction = 1;
        } else {
            cars[i].direction = -1;
        }
    }

    int time = 0;
    while (1) {
        printf("Time: %d\n", time);
        moveCars(cars, 0, TIME_PER_SECOND);
        time += TIME_PER_SECOND;
        usleep(100000);
    }

    return 0;
}