//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_VEHICLES 5
#define MAX_MOVES 20

typedef struct {
    int id;
    float distanceTraveled;
    float averageSpeed;
    int directionChanges;
    float currentSpeed;
    float currentDirection; // in degrees
} Vehicle;

void initializeVehicle(Vehicle *vehicle, int id) {
    vehicle->id = id;
    vehicle->distanceTraveled = 0.0;
    vehicle->averageSpeed = 0.0;
    vehicle->directionChanges = 0;
    vehicle->currentSpeed = 0.0;
    vehicle->currentDirection = 0.0;
}

void updateVehicleStatistics(Vehicle *vehicle, float speed, float distance, float direction) {
    vehicle->currentSpeed = speed;
    vehicle->distanceTraveled += distance;
    vehicle->currentDirection = direction;
    vehicle->directionChanges++;
}

void printVehicleStats(Vehicle *vehicle) {
    printf("Vehicle ID: %d\n", vehicle->id);
    printf("Total Distance Traveled: %.2f meters\n", vehicle->distanceTraveled);
    printf("Average Speed: %.2f m/s\n", vehicle->averageSpeed);
    printf("Direction Changes: %d\n", vehicle->directionChanges);
    printf("Current Speed: %.2f m/s\n", vehicle->currentSpeed);
    printf("Current Direction: %.2f degrees\n\n", vehicle->currentDirection);
}

float calculateAverageSpeed(Vehicle *vehicle) {
    if (vehicle->directionChanges > 0) {
        vehicle->averageSpeed = vehicle->distanceTraveled / vehicle->directionChanges;
    }
    return vehicle->averageSpeed;
}

void simulateVehicleMovement(Vehicle *vehicle) {
    srand(time(0));
    
    for (int i = 0; i < MAX_MOVES; i++) {
        float speed = (rand() % 11) + 5; // Speed between 5 and 15 m/s
        float distance = speed * (rand() % 3 + 1); // Move for 1 to 3 seconds
        float direction = (float)(rand() % 360); // Random direction in degrees

        updateVehicleStatistics(vehicle, speed, distance, direction);
        calculateAverageSpeed(vehicle);

        printf("Move %d: Speed: %.2f m/s, Distance: %.2f meters, Direction: %.2f degrees\n",
               i + 1, speed, distance, direction);
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];

    // Initialize and simulate each vehicle
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initializeVehicle(&vehicles[i], i + 1);
        simulateVehicleMovement(&vehicles[i]);
    }

    // Print statistics for each vehicle
    printf("\nVehicle Statistics:\n");
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printVehicleStats(&vehicles[i]);
    }
    
    return 0;
}