//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_LANES 3
#define NUM_CARS 100
#define MAX_SPEED 100
#define MIN_SPEED 10

typedef struct {
    int x;
    int y;
    int speed;
} Car;

void initCars(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % NUM_ROADS;
        cars[i].y = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

void printCar(Car car) {
    printf("Car %d at (%d,%d) with speed %d\n", car.speed, car.x, car.y, car.speed);
}

void moveCars(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].speed > MIN_SPEED) {
            cars[i].speed--;
        }
    }
}

int main() {
    srand(time(NULL));

    Car cars[NUM_CARS];
    initCars(cars);

    int currentTime = 0;

    while (1) {
        system("clear");

        for (int i = 0; i < NUM_CARS; i++) {
            printCar(cars[i]);
        }

        moveCars(cars);

        currentTime++;

        if (currentTime % 100 == 0) {
            system("clear");
            printf("Current time: %d\n", currentTime);
        }

        usleep(100000);
    }

    return 0;
}