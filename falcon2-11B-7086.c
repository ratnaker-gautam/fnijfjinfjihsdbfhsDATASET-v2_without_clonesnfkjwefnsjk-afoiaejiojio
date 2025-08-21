//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Seed the random number generator

    int numVehicles = 100; // Number of vehicles in the simulation
    int numLanes = 4; // Number of lanes in each direction
    int numSimulationSeconds = 60; // Simulation length in seconds

    int vehicles[numVehicles][3]; // Array to store vehicle positions and velocities
    int lanes[numLanes]; // Array to store lane positions

    for (int i = 0; i < numVehicles; i++) {
        for (int j = 0; j < 3; j++) {
            vehicles[i][j] = rand() % (numLanes + 1) - 1; // Randomly generate initial vehicle position
        }
    }

    for (int i = 0; i < numLanes; i++) {
        lanes[i] = rand() % (numLanes + 1) - 1; // Randomly generate initial lane position
    }

    int maxSpeed = 60; // Maximum vehicle speed

    int currentTime = 0;
    while (currentTime < numSimulationSeconds) {
        // Update vehicle positions and velocities
        for (int i = 0; i < numVehicles; i++) {
            int lane = vehicles[i][0];
            int velocity = vehicles[i][1];

            if (velocity < maxSpeed) {
                vehicles[i][1] += 1; // Increase velocity
                vehicles[i][2] = rand() % numLanes + 1; // Randomly generate new lane
            } else if (velocity == maxSpeed) {
                if (lane < numLanes) {
                    vehicles[i][1] = 0; // Reset velocity
                    vehicles[i][2] = lane + 1; // Move to next lane
                } else {
                    vehicles[i][0] = rand() % numLanes + 1; // Randomly generate new lane position
                    vehicles[i][1] = 0; // Reset velocity
                }
            } else {
                vehicles[i][0] = rand() % numLanes + 1; // Randomly generate new lane position
                vehicles[i][1] = 0; // Reset velocity
            }

            int newLane = vehicles[i][2];
            int newVelocity = vehicles[i][1];

            if (newLane < numLanes && newVelocity > 0) {
                vehicles[i][2] = newLane + 1; // Move to next lane
            }
        }

        // Update lane positions
        for (int i = 0; i < numLanes; i++) {
            lanes[i] = rand() % numLanes + 1; // Randomly generate new lane position
        }

        currentTime++;
    }

    // Print final vehicle positions and velocities
    for (int i = 0; i < numVehicles; i++) {
        printf("Vehicle %d: (%d, %d, %d)\n", i + 1, vehicles[i][0], vehicles[i][1], vehicles[i][2]);
    }

    // Print final lane positions
    for (int i = 0; i < numLanes; i++) {
        printf("Lane %d: %d\n", i + 1, lanes[i]);
    }

    return 0;
}