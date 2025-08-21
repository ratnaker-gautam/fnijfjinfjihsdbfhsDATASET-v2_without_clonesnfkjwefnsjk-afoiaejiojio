//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define ROAD_LENGTH 30
#define CAR_SYMBOL '🚗'
#define EMPTY_SYMBOL ' '
#define HEART_SYMBOL '❤️'

typedef struct {
    int position;
    char symbol;
} Car;

void drawRoad(Car *cars, int carCount) {
    char road[ROAD_LENGTH + 1];
    memset(road, EMPTY_SYMBOL, ROAD_LENGTH);
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < carCount; i++) {
        if (cars[i].position >= 0 && cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = cars[i].symbol;
        }
    }

    printf("\n%s\n", road);
}

void updateCars(Car *cars, int carCount) {
    for (int i = 0; i < carCount; i++) {
        if (rand() % 2) {
            cars[i].position += 1;
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = 0;  // Loop back to start
            }
        }
    }
}

void romanceInTraffic(Car *cars, int carCount) {
    for (int i = 0; i < carCount; i++) {
        if (cars[i].position == (ROAD_LENGTH - 1) / 2) {
            printf("Love is found at the center of the road! %c\n", HEART_SYMBOL);
        }
    }
}

int main() {
    srand(time(NULL));
    int carCount = 5;
    Car *cars = malloc(carCount * sizeof(Car));

    // Initialize cars with position and symbol
    for (int i = 0; i < carCount; i++) {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].symbol = CAR_SYMBOL;
    }

    int simulationTime = 50; // seconds
    for (int t = 0; t < simulationTime; t++) {
        system("clear"); // Clear the terminal in a Linux environment
        drawRoad(cars, carCount);
        updateCars(cars, carCount);
        romanceInTraffic(cars, carCount);
        usleep(200000); // Pause for 0.2 seconds for a smoother animation
    }

    free(cars);
    return 0;
}