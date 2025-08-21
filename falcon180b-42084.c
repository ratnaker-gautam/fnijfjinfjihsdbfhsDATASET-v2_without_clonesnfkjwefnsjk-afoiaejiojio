//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ROADS 6
#define NUM_CARS 50
#define CAR_SPEED_MIN 10
#define CAR_SPEED_MAX 30
#define CAR_DENSITY_MIN 1
#define CAR_DENSITY_MAX 3
#define ROAD_CAPACITY 100

typedef struct {
    int speed;
    int density;
} Car;

typedef struct {
    int numCars;
    int capacity;
} Road;

Road roads[NUM_ROADS];
Car cars[NUM_CARS];

void initRoads() {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].numCars = 0;
        roads[i].capacity = ROAD_CAPACITY;
    }
}

void initCars() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].speed = rand() % (CAR_SPEED_MAX - CAR_SPEED_MIN + 1) + CAR_SPEED_MIN;
        cars[i].density = rand() % (CAR_DENSITY_MAX - CAR_DENSITY_MIN + 1) + CAR_DENSITY_MIN;
    }
}

void printCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Speed %d km/h, Density %d cars/km\n", i+1, cars[i].speed, cars[i].density);
    }
}

int getFreeRoad(int roadIndex) {
    for (int i = 0; i < NUM_ROADS; i++) {
        if (i!= roadIndex && roads[i].numCars < roads[i].capacity) {
            return i;
        }
    }
    return -1;
}

void moveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int currentRoad = getFreeRoad(cars[i].density);
        if (currentRoad!= -1) {
            roads[currentRoad].numCars++;
            printf("Car %d moved to road %d\n", i+1, currentRoad+1);
        }
    }
}

int main() {
    initRoads();
    initCars();
    printf("Initial car distribution:\n");
    printCars();
    moveCars();
    printf("\nFinal car distribution:\n");
    printCars();
    return 0;
}