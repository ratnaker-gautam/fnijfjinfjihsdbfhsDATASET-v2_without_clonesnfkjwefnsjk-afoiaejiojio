//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MIN_SPEED 1
#define MAX_SPEED 100
#define ROAD_LENGTH 1000

// Struct to represent a car
typedef struct {
    int id;
    int speed;
    int position;
    int destination;
} Car;

// Struct to represent a road
typedef struct {
    int length;
    int cars[MAX_CARS];
    int numCars;
} Road;

// Function to initialize the simulation
void initSimulation(Road* roads, Car* cars) {
    // Set random speeds for cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }

    // Set random destinations for cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].destination = rand() % MAX_ROADS;
    }
}

// Function to update the position of a car
void updateCarPosition(Car* car, Road* road) {
    if (car->position >= road->length) {
        car->position = 0;
        car->destination = rand() % MAX_ROADS;
    } else {
        car->position++;
    }
}

// Function to move cars along the roads
void moveCars(Road* roads, Car* cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].destination!= -1) {
            Road* destinationRoad = &roads[cars[i].destination];
            if (destinationRoad->numCars < ROAD_LENGTH) {
                cars[i].position = 0;
                cars[i].destination = -1;
                destinationRoad->cars[destinationRoad->numCars++] = i;
            }
        } else {
            updateCarPosition(&cars[i], &roads[cars[i].position]);
        }
    }
}

// Function to print the current state of the simulation
void printSimulation(Road* roads, Car* cars) {
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: ", i);
        for (int j = 0; j < roads[i].numCars; j++) {
            printf("%d ", roads[i].cars[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    initSimulation(roads, cars);

    while (1) {
        moveCars(roads, cars);
        printSimulation(roads, cars);
        sleep(1);
    }

    return 0;
}