//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARS 10

typedef struct {
    int id;
    int position;
    int speed;
} Car;

typedef struct {
    int greenLightDuration;
    int redLightDuration;
    int cycleTime;
} TrafficLight;

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // start at position 0
        cars[i].speed = rand() % 3 + 1; // speed between 1 and 3
    }
}

void displayTrafficLight(int timeInCycle, TrafficLight *light) {
    if (timeInCycle < light->greenLightDuration) {
        printf("\nTraffic Light: GREEN\n");
    } else {
        printf("\nTraffic Light: RED\n");
    }
}

void updateCarPositions(Car cars[], int numCars, int timeInCycle, TrafficLight *light) {
    for (int i = 0; i < numCars; i++) {
        if (timeInCycle < light->greenLightDuration) {
            cars[i].position += cars[i].speed; // move during green
        }
    }
}

void displayCarPositions(Car cars[], int numCars) {
    printf("Car Positions:\n");
    for (int i = 0; i < numCars; i++) {
        printf("Car %d: Position %d\n", cars[i].id, cars[i].position);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Car cars[MAX_CARS];
    TrafficLight light = {5, 5, 10}; // 5 seconds green, 5 seconds red

    initializeCars(cars, MAX_CARS);

    for (int time = 0; time < 60; time++) { // simulate for 60 seconds
        int timeInCycle = time % light.cycleTime;
        
        displayTrafficLight(timeInCycle, &light);
        updateCarPositions(cars, MAX_CARS, timeInCycle, &light);
        displayCarPositions(cars, MAX_CARS);

        printf("Time elapsed: %d seconds\n", time);
        sleep(1); // sleep for 1 second
    }

    return 0;
}