//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define EMPTY ' '
#define CAR 'C'
#define MAX_SPEED 3
#define MIN_SPEED 1

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[], int numCars);
void printRoad(Car cars[], int numCars);
void moveCars(Car cars[], int numCars);
int canMove(Car* car, Car cars[], int numCars);

int main() {
    Car cars[NUM_CARS];
    srand(time(NULL)); // Seed for random number generation

    initializeCars(cars, NUM_CARS);

    while (1) {
        printRoad(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        usleep(200000); // Pause to simulate time passing
    }

    return 0;
}

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % ROAD_LENGTH; // Random position on the road
        cars[i].speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED + 1); // Random speed
    }
}

void printRoad(Car cars[], int numCars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY; // Initialize road with empty spaces
    }
    road[ROAD_LENGTH] = '\0'; // Null-terminate the string

    for (int i = 0; i < numCars; i++) {
        road[cars[i].position] = CAR; // Place car on the road
    }

    printf("\nCurrent Road State:\n%s\n", road);
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (canMove(&cars[i], cars, numCars)) {
            cars[i].position = (cars[i].position + cars[i].speed) % ROAD_LENGTH; // Move car forward
        }
    }
}

int canMove(Car* car, Car cars[], int numCars) {
    int nextPosition = (car->position + car->speed) % ROAD_LENGTH; // Next position of the car
    
    for (int i = 0; i < numCars; i++) {
        if (i != (car - cars) && cars[i].position == nextPosition) {
            return 0; // Car cannot move to occupied position
        }
    }
    return 1; // Car can move
}