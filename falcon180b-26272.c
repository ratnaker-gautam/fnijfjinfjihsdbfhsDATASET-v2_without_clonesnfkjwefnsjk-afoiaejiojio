//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int speed;
    int position;
} Car;

int main() {
    srand(time(NULL));
    int numCars = rand() % 10 + 1;
    Car cars[numCars];

    for (int i = 0; i < numCars; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % 6 + 1;
        cars[i].position = 0;
    }

    int roadLength = 100;
    int currentPosition[numCars];
    for (int i = 0; i < numCars; i++) {
        currentPosition[i] = 0;
    }

    while (1) {
        for (int i = 0; i < numCars; i++) {
            if (cars[i].position + cars[i].speed <= roadLength) {
                currentPosition[i] += cars[i].speed;
                cars[i].position += cars[i].speed;
            } else {
                currentPosition[i] = 0;
                cars[i].position = 0;
            }
        }

        printf("\n");
        for (int i = 0; i < numCars; i++) {
            printf("Car %d: ", cars[i].id);
            for (int j = 0; j < currentPosition[i]; j++) {
                printf("*");
            }
            printf("\n");
        }

        fflush(stdout);
        usleep(500000);
    }

    return 0;
}