//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 10
#define MAX_DELAY 3

typedef struct {
    int roadId;
    int carId;
    int position;
    int delay;
} car_t;

void initCars(car_t cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].roadId = rand() % NUM_ROADS;
        cars[i].carId = i;
        cars[i].position = 0;
        cars[i].delay = rand() % MAX_DELAY;
    }
}

void moveCars(car_t cars[], int numCars) {
    int i;
    for (i = 0; i < numCars; i++) {
        if (cars[i].position < cars[i].delay) {
            cars[i].position++;
        } else {
            cars[i].position = 0;
            int nextRoad = (cars[i].roadId + 1) % NUM_ROADS;
            while (nextRoad == cars[i].roadId) {
                nextRoad = (nextRoad + 1) % NUM_ROADS;
            }
            cars[i].roadId = nextRoad;
        }
    }
}

void printCars(car_t cars[], int numCars) {
    int i;
    for (i = 0; i < numCars; i++) {
        printf("Car %d is on road %d at position %d with a delay of %d\n", cars[i].carId, cars[i].roadId, cars[i].position, cars[i].delay);
    }
}

int main() {
    srand(time(NULL));
    car_t cars[NUM_CARS];
    initCars(cars);

    int i;
    for (i = 0; i < 100; i++) {
        moveCars(cars, NUM_CARS);
        printCars(cars, NUM_CARS);
    }

    return 0;
}