//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_DELAY 5
#define MIN_DELAY 1

typedef struct {
    int speed;
    int delay;
} Car;

void initCars(Car* cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].delay = rand() % (MAX_DELAY - MIN_DELAY + 1) + MIN_DELAY;
    }
}

void moveCars(Car* cars, int* roadSpeeds, int currentTime) {
    for (int i = 0; i < NUM_CARS; i++) {
        int roadIndex = rand() % NUM_ROADS;
        roadSpeeds[roadIndex] += cars[i].speed;
        if (roadSpeeds[roadIndex] > MAX_SPEED) {
            roadSpeeds[roadIndex] = MAX_SPEED;
        }
        cars[i].delay--;
        if (cars[i].delay <= 0) {
            cars[i].delay = rand() % (MAX_DELAY - MIN_DELAY + 1) + MIN_DELAY;
            roadSpeeds[roadIndex] -= cars[i].speed;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[NUM_CARS];
    initCars(cars);

    int roadSpeeds[NUM_ROADS] = {0};

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("Road %d: ", i+1);
            for (int j = 0; j < roadSpeeds[i]; j++) {
                printf(".");
            }
            printf("\n");
        }
        printf("Press any key to continue...\n");
        getchar();

        moveCars(cars, roadSpeeds, 0);

        for (int i = 0; i < NUM_ROADS; i++) {
            roadSpeeds[i] = 0;
        }
    }

    return 0;
}