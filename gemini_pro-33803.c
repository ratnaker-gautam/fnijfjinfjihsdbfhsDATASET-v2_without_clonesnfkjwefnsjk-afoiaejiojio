//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_VEHICLES 100
#define MAX_SPEED 100
#define MIN_SPEED 20
#define MAX_DISTANCE 1000

typedef struct {
    int x;
    int y;
    int speed;
    int distance;
    bool is_stopped;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void initialize_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = rand() % MAX_DISTANCE;
        vehicles[i].y = rand() % MAX_DISTANCE;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
        vehicles[i].distance = rand() % MAX_DISTANCE;
        vehicles[i].is_stopped = false;
    }
}

void update_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Update the vehicle's position.
        vehicles[i].x += vehicles[i].speed;
        vehicles[i].y += vehicles[i].speed;

        // Update the vehicle's distance.
        vehicles[i].distance -= vehicles[i].speed;

        // Check if the vehicle is stopped.
        if (vehicles[i].distance <= 0) {
            vehicles[i].is_stopped = true;
        }
    }
}

void draw_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Draw the vehicle at its current position.
        printf("%d %d\n", vehicles[i].x, vehicles[i].y);
    }
}

int main() {
    // Initialize the vehicles.
    initialize_vehicles();

    // Update the vehicles.
    update_vehicles();

    // Draw the vehicles.
    draw_vehicles();

    return 0;
}