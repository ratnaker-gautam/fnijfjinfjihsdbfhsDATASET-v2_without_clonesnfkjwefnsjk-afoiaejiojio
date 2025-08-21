//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_SPEED 100

typedef struct {
    int vehicle_id;
    int position;
    int speed;
    int direction;
} vehicle_t;

int main() {
    vehicle_t vehicles[MAX_VEHICLES];
    int num_vehicles = 0;

    // Create vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].vehicle_id = i;
        vehicles[i].position = rand() % 100;
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].direction = rand() % 2; // Randomly choose left or right direction
    }

    // Initialize traffic flow
    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (vehicles[i].direction == 0) {
            vehicles[i].speed = vehicles[i].speed * -1; // Reverse the direction if it's not moving to the right
        }

        if (vehicles[i].position == 0) {
            vehicles[i].direction = 1; // Start moving to the right
        }
    }

    // Run simulation
    while (num_vehicles > 0) {
        // Check for collisions
        for (int i = 0; i < MAX_VEHICLES; i++) {
            for (int j = i + 1; j < MAX_VEHICLES; j++) {
                if (vehicles[i].position == vehicles[j].position && vehicles[i].speed!= vehicles[j].speed) {
                    // Collision!
                    printf("Collision at position %d\n", vehicles[i].position);
                    num_vehicles--;
                }
            }
        }

        // Move vehicles
        for (int i = 0; i < MAX_VEHICLES; i++) {
            if (vehicles[i].direction == 1) {
                vehicles[i].position = vehicles[i].position + vehicles[i].speed;
            } else {
                vehicles[i].position = vehicles[i].position - vehicles[i].speed;
            }

            if (vehicles[i].position < 0) {
                vehicles[i].position = 0;
            } else if (vehicles[i].position >= 100) {
                vehicles[i].position = 100;
            }
        }
    }

    return 0;
}