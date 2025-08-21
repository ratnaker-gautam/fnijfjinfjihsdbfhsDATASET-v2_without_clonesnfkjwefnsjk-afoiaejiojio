//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define EMPTY_SPACE '.'
#define CAR_SYMBOL 'C'
#define MAX_SPEED 3
#define MIN_SPEED 1

typedef struct {
    int position;
    int speed;
} Car;

void initializeCars(Car cars[], int numCars);
void printRoad(Car cars[], int numCars);
void moveCars(Car cars[], int numCars);
int getNextPosition(int currentPos, int speed);

int main() {
    Car cars[NUM_CARS];
    initializeCars(cars, NUM_CARS);

    while (1) {
        system("clear");
        printRoad(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        usleep(500000); // Sleep for 0.5 seconds to slow down the simulation
    }

    return 0;
}

void initializeCars(Car cars[], int numCars) {
    srand(time(NULL));
    for (int i = 0; i < numCars; i++) {
        cars[i].position = (rand() % (ROAD_LENGTH - numCars)) + i; // Ensure cars are distinct
        cars[i].speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED; // Random speed
    }
}

void printRoad(Car cars[], int numCars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY_SPACE;
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < numCars; i++) {
        road[cars[i].position] = CAR_SYMBOL;
    }

    printf("%s\n", road);
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        int nextPos = getNextPosition(cars[i].position, cars[i].speed);
        if (nextPos < ROAD_LENGTH) {
            cars[i].position = nextPos;
        }
    }
}

int getNextPosition(int currentPos, int speed) {
    return currentPos + speed;
}