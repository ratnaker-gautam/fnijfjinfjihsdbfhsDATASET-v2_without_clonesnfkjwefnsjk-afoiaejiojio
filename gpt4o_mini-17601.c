//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VEHICLES 5

typedef struct Vehicle {
    int id;
    int arrival_time;
} Vehicle;

void simulateTraffic(int timeRemaining, Vehicle vehicles[], int count) {
    if (timeRemaining <= 0 || count == 0) {
        return; // Base case: end of simulation or no vehicles
    }

    // Randomly decide whether to add or remove vehicles
    int action = rand() % 2; // 0 to add a vehicle, 1 to remove one
    if (action == 0 && count < MAX_VEHICLES) {
        // Add a vehicle
        Vehicle newVehicle;
        newVehicle.id = count + 1;
        newVehicle.arrival_time = MAX_VEHICLES - count; // Simple ID for arrival
        vehicles[count] = newVehicle;

        printf("Vehicle %d has arrived at time %d.\n", newVehicle.id, newVehicle.arrival_time);
    } else if (count > 0) {
        // Remove a vehicle
        Vehicle departingVehicle = vehicles[count - 1];
        printf("Vehicle %d departed from the intersection.\n", departingVehicle.id);
        // Shift remaining vehicles
        for (int i = count - 1; i > 0; i--) {
            vehicles[i] = vehicles[i - 1];
        }
    }

    // Simulate time passing
    sleep(1); // Wait for 1 second
    printf("Current active vehicles: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", vehicles[i].id);
    }
    printf("\n\n");

    // Recursive call
    simulateTraffic(timeRemaining - 1, vehicles, count + (action == 0 ? 1 : -1));
}

int main() {
    srand(time(NULL)); 
    Vehicle vehicles[MAX_VEHICLES] = {0};
    
    printf("Starting Traffic Flow Simulation...\n");
    simulateTraffic(10, vehicles, 0); // Simulate for 10 time units

    printf("Traffic flow simulation ended.\n");
    return 0;
}