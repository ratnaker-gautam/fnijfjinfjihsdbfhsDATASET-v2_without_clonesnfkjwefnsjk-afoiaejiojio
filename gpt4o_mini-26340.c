//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define ROAD_LENGTH 30
#define NUM_CARS 10
#define MAX_SPEED 3

typedef struct {
    int position;
    int speed;
    bool isMoving;
} Car;

void initializeCars(Car cars[], int num_cars);
void updateCars(Car cars[], int num_cars);
void printRoad(Car cars[], int num_cars);
bool checkCarCollision(Car cars[], int index);

int main() {
    Car cars[NUM_CARS];
    initializeCars(cars, NUM_CARS);

    while (true) {
        printRoad(cars, NUM_CARS);
        updateCars(cars, NUM_CARS);
        sleep(1);
    }

    return 0;
}

void initializeCars(Car cars[], int num_cars) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = rand() % ROAD_LENGTH; // Random initial position
        cars[i].speed = (rand() % MAX_SPEED) + 1; // Random speed between 1 and MAX_SPEED
        cars[i].isMoving = true;
    }
}

void updateCars(Car cars[], int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].isMoving) {
            cars[i].position += cars[i].speed;

            // Wrap around if the car goes beyond the road length
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = cars[i].position % ROAD_LENGTH;
            }

            // Check for collision with other cars
            if (checkCarCollision(cars, i)) {
                printf("Collision detected for car %d at position %d!\n", i, cars[i].position);
                cars[i].isMoving = false; // Stop the car if a collision occurs
            }
        }
    }
}

bool checkCarCollision(Car cars[], int index) {
    for (int j = 0; j < NUM_CARS; j++) {
        if (j != index && cars[j].isMoving && cars[j].position == cars[index].position) {
            return true; // A collision occurred
        }
    }
    return false; // No collision
}

void printRoad(Car cars[], int num_cars) {
    char road[ROAD_LENGTH + 1] = {0}; // +1 for the null terminator
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0';
    
    for (int i = 0; i < num_cars; i++) {
        if (cars[i].isMoving) {
            road[cars[i].position] = 'C'; // Represent the car with 'C'
        }
    }
    
    printf("\r%s", road); // Print the road
    fflush(stdout); // Ensure the output is flushed to the terminal
}