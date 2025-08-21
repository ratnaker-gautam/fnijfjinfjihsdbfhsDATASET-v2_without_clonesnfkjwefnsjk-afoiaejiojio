//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define GREEN_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 5

typedef struct {
    int id;
    char direction; // N, S, E, W
} Vehicle;

void displayTrafficLight(char light) {
    if (light == 'G') {
        printf("Traffic Light: GREEN\n");
    } else if (light == 'R') {
        printf("Traffic Light: RED\n");
    }
}

void processVehicle(Vehicle vehicle) {
    printf("Vehicle %d going %c passed through the intersection.\n", vehicle.id, vehicle.direction);
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;
    
    // Generate random vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        int dir = rand() % 4; // Random direction (0: N, 1: S, 2: E, 3: W)
        if (dir == 0) vehicles[i].direction = 'N';
        else if (dir == 1) vehicles[i].direction = 'S';
        else if (dir == 2) vehicles[i].direction = 'E';
        else vehicles[i].direction = 'W';
        
        vehicleCount++;
    }
    
    char light = 'G'; // Start with green light
    while (vehicleCount > 0) {
        if (light == 'G') {
            displayTrafficLight(light);
            for (int i = 0; i < vehicleCount && i < MAX_VEHICLES; i++) {
                processVehicle(vehicles[i]);
            }
            // Simulate green light duration
            sleep(GREEN_LIGHT_DURATION);
            light = 'R'; // Change to red light
        } else {
            displayTrafficLight(light);
            // Simulate red light duration
            sleep(RED_LIGHT_DURATION);
            light = 'G'; // Change back to green light
        }
        
        // Vehicles that have passed are removed (in this example simulation)
        for (int i = 0; i < vehicleCount; i++) {
            // Remove the first vehicle to simulate it passing
            for (int j = i; j < vehicleCount - 1; j++) {
                vehicles[j] = vehicles[j + 1];
            }
            vehicleCount--;
            break; // Only remove one vehicle each cycle
        }
    }
    
    printf("All vehicles have passed through the intersection.\n");
    return 0;
}