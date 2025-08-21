//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 100
#define ROAD_LENGTH 1000
#define SPEED_LIMIT 60

typedef struct car {
    int id;
    int position;
    int speed;
} car;

int main() {
    srand(time(NULL));

    // Initialize the cars
    car cars[NUM_CARS];
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i;
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % SPEED_LIMIT;
    }

    // Simulate the traffic flow
    int time = 0;
    while (time < 1000) {
        // Update the positions of the cars
        for (int i = 0; i < NUM_CARS; i++) {
            cars[i].position += cars[i].speed;

            // Check if the car has reached the end of the road
            if (cars[i].position >= ROAD_LENGTH) {
                cars[i].position = 0;
            }

            // Check if the car is too close to the car in front of it
            if (i > 0 && cars[i].position - cars[i - 1].position < 50) {
                cars[i].speed -= 10;
            }
        }

        // Print the positions of the cars
        printf("Time: %d\n", time);
        for (int i = 0; i < NUM_CARS; i++) {
            printf("Car %d: Position %d, Speed %d\n", cars[i].id, cars[i].position, cars[i].speed);
        }

        time++;
    }

    return 0;
}