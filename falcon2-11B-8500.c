//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the traffic flow simulation
    int numVehicles = 100;
    int numLanes = 5;
    int vehicleSpeed = 50;
    int maxCapacity = numLanes * (vehicleSpeed * 60) / 60; // Maximum capacity per lane per minute

    // Generate random vehicle arrival times
    int arrivalTime[numVehicles];
    for (int i = 0; i < numVehicles; i++) {
        int randomArrival = rand() % 60; // Random arrival time between 0-59 minutes
        arrivalTime[i] = randomArrival;
    }

    // Simulate traffic flow for 60 minutes
    int trafficFlow[60][numLanes];
    for (int i = 0; i < 60; i++) {
        for (int j = 0; j < numLanes; j++) {
            trafficFlow[i][j] = 0; // Initialize traffic flow
        }
    }

    for (int i = 0; i < numVehicles; i++) {
        int currentTime = i * 60 / numVehicles; // Current simulation time in minutes
        int currentLane = 0; // Starting lane

        while (currentTime < 60) {
            if (trafficFlow[currentTime][currentLane] < maxCapacity) { // If the current lane is not full
                currentLane++; // Move to the next lane
            } else { // If the current lane is full
                int nextLane = (currentLane + 1) % numLanes; // Find the next available lane
                if (trafficFlow[currentTime][nextLane] < maxCapacity) { // If the next lane is available
                    currentLane = nextLane; // Move to the next lane
                } else { // If the next lane is also full
                    break; // Break the loop and move to the next vehicle
                }
            }
            trafficFlow[currentTime][currentLane]++; // Increase traffic flow
        }
    }

    // Print the final traffic flow
    for (int i = 0; i < 60; i++) {
        for (int j = 0; j < numLanes; j++) {
            printf("%d ", trafficFlow[i][j]); // Print the traffic flow
        }
        printf("\n"); // Print new line
    }

    return 0;
}