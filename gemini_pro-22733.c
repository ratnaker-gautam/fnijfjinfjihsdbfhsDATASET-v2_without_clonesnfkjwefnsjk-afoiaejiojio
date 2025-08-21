//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_LANES 3

typedef struct {
    int id;
    int lane;
    int speed;
    int distance;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int num_vehicles = 0;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].lane = rand() % MAX_LANES;
        vehicles[i].speed = rand() % 10;
        vehicles[i].distance = rand() % 100;
    }

    // Simulate traffic flow
    for (int t = 0; t < 100; t++) {
        // Update vehicle positions
        for (int i = 0; i < num_vehicles; i++) {
            vehicles[i].distance += vehicles[i].speed;
        }

        // Check for collisions
        for (int i = 0; i < num_vehicles; i++) {
            for (int j = i + 1; j < num_vehicles; j++) {
                if (vehicles[i].lane == vehicles[j].lane && vehicles[i].distance == vehicles[j].distance) {
                    // Collision!
                    printf("Collision between vehicles %d and %d at time %d\n", vehicles[i].id, vehicles[j].id, t);
                }
            }
        }

        // Print traffic status
        printf("Time: %d\n", t);
        for (int i = 0; i < num_vehicles; i++) {
            printf("Vehicle %d: lane %d, speed %d, distance %d\n", vehicles[i].id, vehicles[i].lane, vehicles[i].speed, vehicles[i].distance);
        }
    }

    return 0;
}