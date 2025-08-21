//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 50
#define MAX_SPEED 10
#define MIN_SPEED 1

// Define the structure for a car
typedef struct {
    int id;
    int speed;
    int road;
} Car;

// Function to initialize the cars
void initCars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].road = 0;
    }
}

// Function to update the position of a car
void updateCar(Car car) {
    int newRoad = (car.road + 1) % NUM_ROADS;
    if (newRoad == 0) {
        newRoad = NUM_ROADS;
    }
    if (car.speed >= MIN_SPEED) {
        car.road = newRoad;
    }
}

// Function to print the current state of the cars
void printCars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d is on road %d at speed %d\n", cars[i].id, cars[i].road, cars[i].speed);
    }
}

int main() {
    srand(time(NULL));
    Car cars[NUM_CARS];
    initCars(cars);

    int i;
    for (i = 0; i < 1000; i++) {
        printCars(cars);
        updateCar(cars[i % NUM_CARS]);
    }

    return 0;
}