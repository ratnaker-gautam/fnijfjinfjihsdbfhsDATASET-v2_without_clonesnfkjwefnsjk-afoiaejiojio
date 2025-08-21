//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define MAX_SPEED 10
#define ROAD_LENGTH 1000

typedef struct {
    int x;
    int y;
    int speed;
} Car;

Car cars[NUM_CARS];

int main() {
    srand(time(NULL));

    // Initialize the cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % MAX_SPEED;
    }

    // The main simulation loop
    while (1) {
        // Update the positions of the cars
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].x += cars[i].speed;
            if (cars[i].x > ROAD_LENGTH) {
                cars[i].x = 0;
            }
        }

        // Draw the cars
        for (int i = 0; i < NUM_CARS; i++) {
            printf("Car %d: (%d, %d)\n", i, cars[i].x, cars[i].y);
        }

        // Check for collisions
        for (int i = 0; i < NUM_CARS; i++) {
            for (int j = i + 1; j < NUM_CARS; j++) {
                if (cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                    printf("Collision between cars %d and %d\n", i, j);
                }
            }
        }

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}