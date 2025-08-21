//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROAD_LENGTH 10  // Length of the road
#define NUM_CARS 5      // Number of cars in the simulation
#define MAX_SPEED 3     // Maximum speed of cars
#define MIN_SPEED 1     // Minimum speed of cars

typedef struct {
    int position;
    int speed;
    bool isMoving;
} Car;

void initializeCars(Car cars[], int size) {
    for (int i = 0; i < size; i++) {
        cars[i].position = i; // Starting positions
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED; // Random speed
        cars[i].isMoving = true; // All cars start moving
    }
}

void printRoad(Car cars[], int size) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate string

    for (int i = 0; i < size; i++) {
        if (cars[i].isMoving && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = 'C'; // Mark the position of the car
        }
    }

    printf("%s\n", road);
}

void updateCarPositions(Car cars[], int size) {
    for (int i = 0; i < size; i++) {
        if (cars[i].isMoving) {
            cars[i].position += cars[i].speed;
            // Check if the car goes beyond the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].isMoving = false; // Mark the car as stopped
                cars[i].position = ROAD_LENGTH - 1; // Constrain to road
            }
        }
    }
}

bool allCarsStopped(Car cars[], int size) {
    for (int i = 0; i < size; i++) {
        if (cars[i].isMoving) {
            return false;
        }
    }
    return true; // All cars are stopped
}

void simulateTraffic() {
    Car cars[NUM_CARS];
    initializeCars(cars, NUM_CARS);

    int timestep = 0;
    while (!allCarsStopped(cars, NUM_CARS)) {
        printf("Time: %d\n", timestep);
        printRoad(cars, NUM_CARS);
        updateCarPositions(cars, NUM_CARS);
        sleep(1); // Pause for a second for visibility
        timestep++;
    }

    printf("All cars have stopped.\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator
    printf("Welcome to the Traffic Flow Simulation.\n");
    printf("A Sherlock Holmes style simulation of cars cruising down the road.\n");
    simulateTraffic();
    return 0;
}