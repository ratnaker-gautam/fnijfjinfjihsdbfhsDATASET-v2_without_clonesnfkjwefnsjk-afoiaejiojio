//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_DISTANCE 100
#define MIN_DISTANCE 1

typedef struct car {
    int speed;
    int distance;
} car;

int main() {
    srand(time(NULL));

    int num_cars = rand() % MAX_CARS + 1;
    car cars[num_cars];

    for (int i = 0; i < num_cars; i++) {
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
    }

    while (1) {
        for (int i = 0; i < num_cars; i++) {
            if (cars[i].distance > 0) {
                cars[i].distance -= cars[i].speed;
            } else {
                cars[i].speed = 0;
            }
        }

        for (int i = 0; i < num_cars; i++) {
            for (int j = i + 1; j < num_cars; j++) {
                if (cars[i].distance == cars[j].distance) {
                    cars[i].speed = 0;
                    cars[j].speed = 0;
                }
            }
        }

        for (int i = 0; i < num_cars; i++) {
            printf("Car %d: speed = %d, distance = %d\n", i, cars[i].speed, cars[i].distance);
        }
        printf("\n");

        if (all_cars_stopped(cars, num_cars)) {
            break;
        }
    }

    return 0;
}

int all_cars_stopped(car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].speed > 0) {
            return 0;
        }
    }
    return 1;
}