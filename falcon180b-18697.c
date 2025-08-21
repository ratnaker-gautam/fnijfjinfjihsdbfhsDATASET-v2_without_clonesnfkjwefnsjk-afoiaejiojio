//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROAD_LENGTH 100
#define NUM_VEHICLES 50
#define MAX_SPEED 10
#define MIN_SPEED 1
#define DELAY 100

int main() {
    int road[ROAD_LENGTH];
    int i, j;
    int num_vehicles = 0;
    int speeds[NUM_VEHICLES];
    int directions[NUM_VEHICLES];
    int positions[NUM_VEHICLES];

    // Initialize random seed
    srand(time(NULL));

    // Generate random speeds, directions, and positions for vehicles
    for (i = 0; i < NUM_VEHICLES; i++) {
        speeds[i] = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        directions[i] = rand() % 2;
        positions[i] = rand() % ROAD_LENGTH;
        road[positions[i]] = 1;
        num_vehicles++;
    }

    // Print initial road conditions
    printf("Initial road conditions:\n");
    for (i = 0; i < ROAD_LENGTH; i++) {
        if (road[i] == 1) {
            printf("Vehicle at position %d\n", i);
        }
    }

    // Simulate traffic flow
    while (1) {
        for (i = 0; i < num_vehicles; i++) {
            j = (i + 1) % num_vehicles;

            // Check if the vehicle in front is too close
            if (directions[i] == 1 && directions[j] == 1 &&
                positions[i] - positions[j] <= speeds[j]) {
                printf("Collision detected between vehicles %d and %d\n", i, j);
                exit(0);
            }

            // Move the vehicle forward
            if (directions[i] == 1) {
                positions[i] += speeds[i];
            } else {
                positions[i] -= speeds[i];
            }

            // Check if the vehicle has reached the end of the road
            if (positions[i] >= ROAD_LENGTH - 1 || positions[i] <= 0) {
                road[positions[i]] = 0;
                num_vehicles--;
                i--;
                continue;
            }

            // Check if the vehicle needs to change direction
            if (positions[i] == ROAD_LENGTH / 2) {
                directions[i] =!directions[i];
            }

            // Update the road conditions
            road[positions[i]] = 1;
        }

        // Delay simulation
        usleep(DELAY * 1000);
    }

    return 0;
}