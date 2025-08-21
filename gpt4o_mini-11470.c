//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ROAD_LENGTH 100
#define NUM_CARS 10
#define CAR_SYMBOL '🚗'
#define EMPTY_SPACE ' '

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % (ROAD_LENGTH - 1);
        cars[i].speed = rand() % 3 + 1; // Speed between 1 and 3
    }
}

void printRoad(Car cars[NUM_CARS]) {
    char road[ROAD_LENGTH];

    // Initialize road with empty spaces
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY_SPACE;
    }

    // Place cars on the road
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = CAR_SYMBOL;
        }
    }

    // Print the road as a string
    for (int i = 0; i < ROAD_LENGTH; i++) {
        printf("%c", road[i]);
    }
    printf("\n");
}

void updateCarPositions(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;
        
        // Reset position if it exceeds road length
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = 0;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Car cars[NUM_CARS];
    
    initializeCars(cars);

    while (1) {
        printf("\033[H\033[J"); // Clear console (works in Linux)
        printRoad(cars);
        updateCarPositions(cars);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}