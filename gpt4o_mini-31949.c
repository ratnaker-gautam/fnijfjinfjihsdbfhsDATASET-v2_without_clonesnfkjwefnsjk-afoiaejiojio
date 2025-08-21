//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define CAR_SYMBOL 'A'

typedef struct {
    int position;
    char symbol;
} Car;

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].symbol = CAR_SYMBOL + (i % 26);  // Different symbols for each car
    }
}

void printRoad(Car cars[], int numCars) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = ' ';  // Empty space
    }
    road[ROAD_LENGTH] = '\0';  // Null-terminate the string

    for (int i = 0; i < numCars; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = cars[i].symbol;  // Place the car symbol on the road
        }
    }

    printf("\r%s", road);   // Print the road with cars
    fflush(stdout);        // Flush stdout to display the road immediately
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].position < ROAD_LENGTH - 1) {
            cars[i].position++;  // Move car forward by one position
        }
    }
}

int main() {
    srand(time(0));  // Seed for randomness
    Car cars[NUM_CARS];

    initializeCars(cars, NUM_CARS);
    printf("A Love Story on the Road:\n");
    printf("As the sun began to set, shadows danced across the asphalt\n");
    printf("where our beloved cars awaited a journey together.\n");
    
    for (int i = 0; i < 100; i++) {
        printRoad(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        usleep(200000);  // Slow down for visual effect
    }

    printf("\nThe cars rolled on, hand in hand...\n");
    printf("Like lovers in the sunset, they moved together,\n");
    printf("each engine purring, whispering secrets beneath the stars.\n");
    
    return 0;
}