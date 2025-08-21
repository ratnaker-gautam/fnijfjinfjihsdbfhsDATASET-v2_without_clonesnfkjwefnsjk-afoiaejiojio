//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_CARS 10
#define ROAD_LENGTH 100
#define MAX_SPEED 5
#define STOP_DISTANCE 10

typedef struct {
    int position;
    int speed;
    int id;
    int stopping;
} Car;

void initializeCars(Car cars[]);
void updateCar(Car *car, Car cars[], int numCars);
void printRoad(Car cars[]);
int isStopped(Car cars[], Car *car);

int main() {
    Car cars[NUM_CARS];
    srand(time(0));  // Seed for randomness
    initializeCars(cars);

    for (int i = 0; i < 50; i++) {  // Run for 50 time steps
        printf("Time step %d:\n", i);
        for (int j = 0; j < NUM_CARS; j++) {
            updateCar(&cars[j], cars, NUM_CARS);
        }
        printRoad(cars);
        usleep(500000); // sleep for half a second
    }

    return 0;
}

void initializeCars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % (ROAD_LENGTH / NUM_CARS) + (i * (ROAD_LENGTH / NUM_CARS));
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].id = i;
        cars[i].stopping = 0;
    }
}

void updateCar(Car *car, Car cars[], int numCars) {
    if (car->stopping > 0) {
        car->stopping--;
    } else {
        // Check for cars in front
        for (int i = 0; i < numCars; i++) {
            if (i != car->id && cars[i].position > car->position && cars[i].position - car->position < STOP_DISTANCE) {
                if (car->speed > 0) {
                    car->speed--; // Decelerate if there's a car ahead
                }
                car->stopping = (int)((cars[i].position - car->position) / 2); // Random stopping logic
                break;
            }
        }
        
        // Speed up if not at max speed
        if (car->speed < MAX_SPEED) {
            car->speed++;
        }
        
        // Update position
        car->position += car->speed;
        
        // Keep within road boundaries
        if (car->position >= ROAD_LENGTH) {
            car->position = ROAD_LENGTH - 1;
            car->speed = 0; // Stop if reached the end
        }
    }
}

void printRoad(Car cars[]) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate the string
    
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = '0' + cars[i].id; // Represent car by its ID
        }
    }

    printf("%s\n", road);
}

int isStopped(Car cars[], Car *car) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (i != car->id && cars[i].position <= car->position + STOP_DISTANCE) {
            return 1; // There's a car close enough to stop
        }
    }
    return 0;
}