//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 3
#define NUM_CARS 10
#define MAX_SPEED 100
#define MIN_SPEED 10
#define TIME_INTERVAL 100

typedef struct {
    int road;
    int lane;
    int speed;
    int position;
} Car;

void initCars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        cars[i].position = 0;
    }
}

void moveCars(Car cars[], int road, int direction) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].road == road && cars[i].lane == direction) {
            cars[i].position += cars[i].speed;
            if (cars[i].position > 100) {
                cars[i].position = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Car cars[NUM_CARS];
    initCars(cars);

    while (1) {
        int i;
        for (i = 0; i < NUM_ROADS; i++) {
            printf("Road %d:\n", i + 1);
            for (int j = 0; j < NUM_LANES; j++) {
                printf(" ");
            }
            printf("\n");
        }

        moveCars(cars, 0, 1);
        moveCars(cars, 1, 1);
        moveCars(cars, 2, 1);
        moveCars(cars, 3, 1);

        usleep(TIME_INTERVAL * 1000);
        system("clear");
    }

    return 0;
}