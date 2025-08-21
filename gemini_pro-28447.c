//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define ROAD_LENGTH 1000 // in meters
#define NUM_CARS 100
#define MAX_SPEED 30 // in meters per second
#define MIN_SPEED 10 // in meters per second
#define SAFE_DISTANCE 5 // in meters

// Structs
typedef struct {
    double x; // in meters
    double speed; // in meters per second
} Car;

// Function prototypes
void initialize_cars(Car *cars, int num_cars);
void update_cars(Car *cars, int num_cars, double dt);
void draw_cars(Car *cars, int num_cars);

// Main function
int main() {
    // Initialize cars
    Car cars[NUM_CARS];
    initialize_cars(cars, NUM_CARS);

    // Update cars
    double dt = 0.1; // in seconds
    for (int t = 0; t < 1000; t++) {
        update_cars(cars, NUM_CARS, dt);
    }

    // Draw cars
    draw_cars(cars, NUM_CARS);

    return 0;
}

// Functions
void initialize_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        cars[i].x = i * ROAD_LENGTH / num_cars;
        cars[i].speed = MIN_SPEED + (rand() / (RAND_MAX / (MAX_SPEED - MIN_SPEED)));
    }
}

void update_cars(Car *cars, int num_cars, double dt) {
    for (int i = 0; i < num_cars; i++) {
        // Update position
        double dx = cars[i].speed * dt;
        cars[i].x += dx;

        // Check for collisions
        for (int j = i + 1; j < num_cars; j++) {
            double distance = cars[j].x - cars[i].x;
            if (distance < SAFE_DISTANCE) {
                // Apply brakes
                cars[i].speed = fmin(cars[i].speed, cars[j].speed - SAFE_DISTANCE / dt);
            }
        }
    }
}

void draw_cars(Car *cars, int num_cars) {
    for (int i = 0; i < num_cars; i++) {
        printf("Car %d: x = %f, speed = %f\n", i, cars[i].x, cars[i].speed);
    }
}