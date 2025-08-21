//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define SIMULATION_STEPS 100
#define EMPTY ' '

typedef struct {
    int position;
    char symbol;
} Car;

void initializeCars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].symbol = 'C';
    }
}

void displayRoad(Car cars[], int num_cars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < num_cars; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = cars[i].symbol;
        }
    }
    
    printf("Road: %s\n", road);
}

void moveCars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        // Move each car randomly left or right
        if (rand() % 2 == 0) {
            cars[i].position += 1; // Move right
        } else {
            cars[i].position -= 1; // Move left
        }

        // Keep the cars within road boundaries
        if (cars[i].position < 0) {
            cars[i].position = 0;
        } 
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = ROAD_LENGTH - 1;
        }
    }
}

void runSimulation(int num_steps, int num_cars) {
    Car cars[NUM_CARS];
    initializeCars(cars, num_cars);
    
    for (int step = 0; step < num_steps; step++) {
        printf("Step %d:\n", step + 1);
        displayRoad(cars, num_cars);
        moveCars(cars, num_cars);
        usleep(500000); // Sleep for 0.5 second for better visualization
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    runSimulation(SIMULATION_STEPS, NUM_CARS);
    return 0;
}