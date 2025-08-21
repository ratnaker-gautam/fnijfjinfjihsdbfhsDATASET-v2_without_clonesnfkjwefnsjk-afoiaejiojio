//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define NUM_CARS 10
#define EMPTY ' '
#define CAR 'C'
#define DELAY 300000 // delay in microseconds

typedef struct {
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];

void initializeCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = rand() % ROAD_LENGTH; // Random start position
        cars[i].speed = (rand() % 3) + 1; // Speed between 1 and 3
    }
}

void printRoad() {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
    road[ROAD_LENGTH] = '\0'; // Null terminate the string

    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].position < ROAD_LENGTH) {
            road[cars[i].position] = CAR;
        }
    }

    printf("\r%s", road);
    fflush(stdout);
}

void updatePositions() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Update position according to speed
        cars[i].position += cars[i].speed;

        // Wrap around if the car goes past the end of the road
        if (cars[i].position >= ROAD_LENGTH) {
            cars[i].position = cars[i].position % ROAD_LENGTH; // wrap-around
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeCars();

    while (1) {
        printRoad();
        updatePositions();
        usleep(DELAY); // Delay for smooth animation
    }

    return 0;
}