//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROAD_LENGTH 1000.0
#define CAR_LENGTH 5.0
#define CAR_SPEED_LIMIT 100.0

typedef struct {
    double position;
    double speed;
} Car;

int main() {
    int num_cars = 100;
    Car cars[num_cars];

    // Initialize cars
    for (int i = 0; i < num_cars; i++) {
        cars[i].position = i * ROAD_LENGTH / (num_cars - 1);
        cars[i].speed = CAR_SPEED_LIMIT;
    }

    // Simulation loop
    int t = 0;
    while (t < 1000) {
        // Update car positions
        for (int i = 0; i < num_cars; i++) {
            cars[i].position += cars[i].speed * t;
        }

        // Check for collisions
        for (int i = 0; i < num_cars; i++) {
            for (int j = i + 1; j < num_cars; j++) {
                if (cars[i].position + CAR_LENGTH > cars[j].position) {
                    // Collision!
                    cars[i].speed = 0.0;
                    cars[j].speed = 0.0;
                }
            }
        }

        // Print the state of the simulation
        printf("Time: %d\n", t);
        for (int i = 0; i < num_cars; i++) {
            printf("Car %d: position = %f, speed = %f\n", i, cars[i].position, cars[i].speed);
        }

        t++;
    }

    return 0;
}