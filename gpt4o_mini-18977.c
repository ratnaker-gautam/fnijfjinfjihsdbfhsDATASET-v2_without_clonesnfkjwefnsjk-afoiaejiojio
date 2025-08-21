//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define SIMULATION_TIME 30 // in seconds
#define MAX_SPEED 3

typedef struct Car {
    int position;
    int speed;
} Car;

void initializeCars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = i * (ROAD_LENGTH / NUM_CARS);
        cars[i].speed = 1 + rand() % MAX_SPEED; // Random speed between 1 and MAX_SPEED
    }
}

void printRoad(Car *cars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = 'C'; // Mark car position with a 'C'
        }
    }

    printf("%s\n", road);
}

void moveCars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position += cars[i].speed;

        // Set position to road length if it goes beyond
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = ROAD_LENGTH - 1; // Stop at the end
        }
    }
}

void runSimulation() {
    Car *cars = (Car*)malloc(sizeof(Car) * NUM_CARS);
    if (!cars) {
        fprintf(stderr, "Memory allocation failed!\n");
        return;
    }

    srand(time(NULL));
    initializeCars(cars);

    int elapsedTime = 0;
    while (elapsedTime < SIMULATION_TIME) {
        printRoad(cars);
        moveCars(cars);
        elapsedTime++;
        usleep(300000); // Sleep for 300 milliseconds for a smoother view
        printf("\n");
    }

    free(cars);
    printf("Simulation ended! What fun!\n");
}

int main() {
    printf("🌞 Welcome to the Happy Traffic Flow Simulation! 🌞\n");
    printf("Watch the cars zoom across the road! 🏎️💨\n");
    runSimulation();
    return 0;
}