//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
// TrafficFlowSimulation.c

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define NUM_LANES 3
#define TIME_STEP 10
#define MAX_SPEED 50
#define MAX_ACCEL 5
#define MAX_DECEL 5

// Car structure
typedef struct {
    int id;
    int lane;
    int speed;
    int accel;
    int decel;
    int time;
} Car;

// Lane structure
typedef struct {
    int id;
    int speed;
    int accel;
    int decel;
    int time;
} Lane;

// Function to initialize cars
void initCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].id = i;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = 0;
        cars[i].accel = 0;
        cars[i].decel = 0;
        cars[i].time = 0;
    }
}

// Function to update cars
void updateCars(Car cars[], int numCars, int timeStep) {
    for (int i = 0; i < numCars; i++) {
        cars[i].speed += cars[i].accel;
        cars[i].time += timeStep;
        if (cars[i].speed > MAX_SPEED) {
            cars[i].speed = MAX_SPEED;
        } else if (cars[i].speed < 0) {
            cars[i].speed = 0;
        }
    }
}

// Function to update lanes
void updateLanes(Lane lanes[], int numLanes, int timeStep) {
    for (int i = 0; i < numLanes; i++) {
        lanes[i].speed += lanes[i].accel;
        lanes[i].time += timeStep;
        if (lanes[i].speed > MAX_SPEED) {
            lanes[i].speed = MAX_SPEED;
        } else if (lanes[i].speed < 0) {
            lanes[i].speed = 0;
        }
    }
}

// Function to calculate traffic flow
void calculateTrafficFlow(Car cars[], int numCars, Lane lanes[], int numLanes) {
    for (int i = 0; i < numCars; i++) {
        for (int j = 0; j < numLanes; j++) {
            if (cars[i].lane == lanes[j].id) {
                if (cars[i].speed > lanes[j].speed) {
                    cars[i].accel = MAX_ACCEL;
                } else if (cars[i].speed < lanes[j].speed) {
                    cars[i].decel = MAX_DECEL;
                } else {
                    cars[i].accel = 0;
                    cars[i].decel = 0;
                }
            }
        }
    }
}

// Function to print cars and lanes
void printCarsAndLanes(Car cars[], int numCars, Lane lanes[], int numLanes) {
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Lane %d, Speed %d, Accel %d, Decel %d, Time %d\n", cars[i].id, cars[i].lane, cars[i].speed, cars[i].accel, cars[i].decel, cars[i].time);
    }
    for (int i = 0; i < numLanes; i++) {
        printf("Lane %d: Speed %d, Accel %d, Decel %d, Time %d\n", lanes[i].id, lanes[i].speed, lanes[i].accel, lanes[i].decel, lanes[i].time);
    }
}

int main() {
    srand(time(NULL));

    // Initialize cars
    Car cars[NUM_CARS];
    initCars(cars, NUM_CARS);

    // Initialize lanes
    Lane lanes[NUM_LANES];
    for (int i = 0; i < NUM_LANES; i++) {
        lanes[i].id = i;
        lanes[i].speed = 0;
        lanes[i].accel = 0;
        lanes[i].decel = 0;
        lanes[i].time = 0;
    }

    // Update cars and lanes
    for (int t = 0; t < 1000; t++) {
        updateCars(cars, NUM_CARS, TIME_STEP);
        updateLanes(lanes, NUM_LANES, TIME_STEP);
        calculateTrafficFlow(cars, NUM_CARS, lanes, NUM_LANES);
        printCarsAndLanes(cars, NUM_CARS, lanes, NUM_LANES);
    }

    return 0;
}