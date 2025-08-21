//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 50
#define NUM_LANES 3
#define MAX_SPEED 100
#define MIN_SPEED 10

typedef struct {
    int id;
    int speed;
    int lane;
    int position;
    int destination;
} Car;

void initCars(Car cars[], int numCars) {
    srand(time(NULL));
    for (int i = 0; i < numCars; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].position = 0;
        cars[i].destination = rand() % NUM_ROADS;
    }
}

void printCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: speed %d, lane %d, position %d, destination %d\n",
               cars[i].id, cars[i].speed, cars[i].lane, cars[i].position, cars[i].destination);
    }
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        int road = cars[i].destination;
        int distance = abs(cars[i].position - cars[i].destination) / cars[i].speed;
        if (distance <= 1) {
            cars[i].position = cars[i].destination;
            cars[i].destination = rand() % NUM_ROADS;
        } else {
            cars[i].position += cars[i].speed;
        }
    }
}

int main() {
    Car cars[NUM_CARS];
    initCars(cars, NUM_CARS);

    while (1) {
        system("clear");
        printCars(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        printf("\n");
        sleep(1);
    }

    return 0;
}