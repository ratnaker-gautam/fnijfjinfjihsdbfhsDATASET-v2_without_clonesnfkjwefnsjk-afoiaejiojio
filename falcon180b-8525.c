//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define RED_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

typedef struct {
    int row;
    int col;
    int speed;
    int direction;
} Car;

void initCars(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED);
        cars[i].direction = rand() % 2;
    }
}

void printCars(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].direction) {
            printf("^");
        } else {
            printf("v");
        }
    }
    printf("\n");
}

void moveCars(Car cars[NUM_CARS], int light) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (light == GREEN_LIGHT_DURATION) {
            if (cars[i].direction) {
                cars[i].row--;
            } else {
                cars[i].row++;
            }
        } else if (light == RED_LIGHT_DURATION) {
            if (cars[i].direction) {
                cars[i].row++;
            } else {
                cars[i].row--;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[NUM_CARS];
    initCars(cars);

    int light = RED_LIGHT_DURATION;

    while (1) {
        system("clear");
        printCars(cars);

        if (light == RED_LIGHT_DURATION) {
            light = GREEN_LIGHT_DURATION;
        } else if (light == GREEN_LIGHT_DURATION) {
            light = RED_LIGHT_DURATION;
        }

        moveCars(cars, light);

        usleep(100000);
    }

    return 0;
}