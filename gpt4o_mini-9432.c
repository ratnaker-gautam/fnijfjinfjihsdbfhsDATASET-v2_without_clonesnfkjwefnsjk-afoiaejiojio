//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define EMPTY '.'
#define CAR 'C'

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car* cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = i * (ROAD_LENGTH / NUM_CARS);  // Distribute cars along the road
        cars[i].speed = 1 + rand() % 3;  // Random speed: 1 to 3
    }
}

void printRoad(Car* cars) {
    char road[ROAD_LENGTH];
    
    // Initialize road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = CAR;
        }
    }
    
    // Print the road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        putchar(road[i]);
    }
    putchar('\n');
}

void updateCarPositions(Car* cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position + cars[i].speed < ROAD_LENGTH) {
            cars[i].position += cars[i].speed;
        } else {
            cars[i].position = ROAD_LENGTH - 1; // Prevent going beyond the road
        }
        
        // Simple collision avoidance: slow down if close to another car
        for (int j = 0; j < NUM_CARS; j++) {
            if (i != j && cars[i].position == cars[j].position) {
                cars[i].speed = 1; // Reduce speed if a car is in front
            }
        }
        
        // Randomly speed up or slow down
        if (rand() % 10 < 3) {
            cars[i].speed = 1 + rand() % 3; // Random speed adjustment
        }
    }
}

int main() {
    srand(time(NULL));
    
    Car cars[NUM_CARS];
    initializeCars(cars);
    
    for (int t = 0; t < 30; t++) {  // Simulate for 30 time units
        printf("Time: %d\n", t);
        printRoad(cars);
        updateCarPositions(cars);
        usleep(500000); // Sleep for half a second
    }
    
    printf("Simulation ended.\n");
    return 0;
}