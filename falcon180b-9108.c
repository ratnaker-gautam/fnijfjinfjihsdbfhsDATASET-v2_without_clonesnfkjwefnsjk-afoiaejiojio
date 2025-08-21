//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 50
#define MAX_DELAY 5

typedef struct {
    int road;
    int delay;
} Car;

void generateCars(Car cars[], int numCars) {
    int i;
    srand(time(0));
    for (i = 0; i < numCars; i++) {
        cars[i].road = rand() % NUM_ROADS;
        cars[i].delay = rand() % MAX_DELAY;
    }
}

void moveCars(Car cars[], int numCars, int currentTime) {
    int i;
    for (i = 0; i < numCars; i++) {
        if (cars[i].delay > currentTime) {
            cars[i].delay--;
        } else {
            printf("Car %d has reached its destination.\n", i);
        }
    }
}

int main() {
    Car cars[NUM_CARS];
    generateCars(cars, NUM_CARS);
    int i, j, currentTime = 0;

    while (1) {
        printf("\nCurrent time: %d\n", currentTime);
        for (i = 0; i < NUM_ROADS; i++) {
            printf("Road %d:\n", i);
            for (j = 0; j < NUM_CARS; j++) {
                if (cars[j].road == i) {
                    printf("  Car %d (%d)\n", j, cars[j].delay);
                }
            }
        }
        moveCars(cars, NUM_CARS, currentTime);
        currentTime++;
        if (currentTime == MAX_DELAY * NUM_CARS) {
            break;
        }
    }

    return 0;
}