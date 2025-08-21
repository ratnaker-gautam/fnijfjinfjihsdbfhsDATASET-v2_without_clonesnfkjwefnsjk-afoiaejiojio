//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_LANES 3
#define NUM_CARS 50
#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct {
    int x;
    int y;
    int speed;
    int lane;
} Car;

void initCars(Car cars[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % NUM_ROADS;
        cars[i].y = rand() % NUM_LANES;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].lane = rand() % NUM_LANES;
    }
}

void printCar(Car car, int road, int lane) {
    if (car.x == road && car.y == lane) {
        printf("C");
    } else {
        printf(" ");
    }
}

void moveCars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x++;
        if (cars[i].x >= NUM_ROADS) {
            cars[i].x = 0;
        }
        cars[i].speed = (cars[i].speed + 1) % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

int main() {
    Car cars[NUM_CARS];
    initCars(cars);

    int road = 0;
    while (1) {
        system("clear");
        for (int i = 0; i < NUM_ROADS; i++) {
            for (int j = 0; j < NUM_LANES; j++) {
                printCar(cars[(road * NUM_LANES + j) % NUM_CARS], i, j);
            }
        }
        moveCars(cars);
        road++;
        if (road >= NUM_ROADS) {
            road = 0;
        }
        usleep(100000);
    }

    return 0;
}