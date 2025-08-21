//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define ROAD_LENGTH 1000  // in meters
#define NUM_VEHICLES 50   // number of vehicles
#define MAX_SPEED 30     // in meters per second
#define MIN_SPEED 10     // in meters per second
#define SAFE_DISTANCE 10  // in meters

typedef struct {
    double x;            // position in meters
    double v;            // velocity in meters per second
    double a;            // acceleration in meters per second squared
    double desired_v;   // desired velocity in meters per second
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void initializeVehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = ROAD_LENGTH * i / (NUM_VEHICLES - 1);
        vehicles[i].v = MIN_SPEED + (double)rand() / RAND_MAX * (MAX_SPEED - MIN_SPEED);
        vehicles[i].a = 0;
        vehicles[i].desired_v = vehicles[i].v;
    }
}

void updateVehicles(double dt) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Calculate the acceleration of the vehicle
        double a = 0;
        if (i > 0) {
            double dx = vehicles[i].x - vehicles[i - 1].x;
            double dv = vehicles[i].v - vehicles[i - 1].v;
            if (dx < SAFE_DISTANCE) {
                a = -dv * dv / (2 * dx);
            }
        }
        if (vehicles[i].v < vehicles[i].desired_v) {
            a += 1;
        } else if (vehicles[i].v > vehicles[i].desired_v) {
            a -= 1;
        }

        // Update the velocity and position of the vehicle
        vehicles[i].v += a * dt;
        vehicles[i].x += vehicles[i].v * dt;
    }
}

void drawVehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("|");
    }
    printf("\n");
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("o");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initializeVehicles();

    // Simulation loop
    for (int t = 0; t < 1000; t++) {
        updateVehicles(0.1);
        drawVehicles();
    }

    return 0;
}