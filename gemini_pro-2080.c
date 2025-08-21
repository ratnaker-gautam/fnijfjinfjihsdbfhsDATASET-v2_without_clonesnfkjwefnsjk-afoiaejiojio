//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_VEHICLES 100
#define ROAD_LENGTH 1000
#define MAX_SPEED 100

typedef struct {
    double x;
    double y;
    double speed;
    double desired_speed;
    double acceleration;
    double length;
    double width;
} Vehicle;

Vehicle vehicles[NUM_VEHICLES];

void init_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].x = (double)rand() / RAND_MAX * ROAD_LENGTH;
        vehicles[i].y = (double)rand() / RAND_MAX * ROAD_LENGTH;
        vehicles[i].speed = (double)rand() / RAND_MAX * MAX_SPEED;
        vehicles[i].desired_speed = vehicles[i].speed;
        vehicles[i].acceleration = 0.0;
        vehicles[i].length = 5.0;
        vehicles[i].width = 2.0;
    }
}

void update_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Update the vehicle's acceleration.
        double desired_acceleration = 0.0;
        if (vehicles[i].speed < vehicles[i].desired_speed) {
            desired_acceleration = 1.0;
        } else if (vehicles[i].speed > vehicles[i].desired_speed) {
            desired_acceleration = -1.0;
        }
        vehicles[i].acceleration = 0.5 * desired_acceleration;

        // Update the vehicle's speed.
        vehicles[i].speed += vehicles[i].acceleration;

        // Update the vehicle's position.
        vehicles[i].x += vehicles[i].speed;
        vehicles[i].y += vehicles[i].speed;
    }
}

void draw_vehicles() {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Draw the vehicle as a rectangle.
        printf("Vehicle %d: x = %.2f, y = %.2f, speed = %.2f\n", i, vehicles[i].x, vehicles[i].y, vehicles[i].speed);
    }
}

int main() {
    init_vehicles();

    for (int i = 0; i < 100; i++) {
        update_vehicles();
        draw_vehicles();
    }

    return 0;
}