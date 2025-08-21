//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_VEHICLES 10
#define MAX_LENGTH 20

typedef struct {
    char name[MAX_LENGTH];
    int speed;
    int position;
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name, int speed) {
    snprintf(v->name, MAX_LENGTH, "%s", name);
    v->speed = speed;
    v->position = 0;
}

void moveVehicle(Vehicle *v) {
    v->position += v->speed;
    printf("%s is now at position: %d\n", v->name, v->position);
}

void displayVehicleStatus(const Vehicle *v) {
    printf("Vehicle Name: %s\nSpeed: %d\nPosition: %d\n", v->name, v->speed, v->position);
}

void simulateVehicles(Vehicle vehicles[], int count, int duration) {
    for (int t = 0; t < duration; t++) {
        printf("\n--- Time: %d ---\n", t);
        for (int i = 0; i < count; i++) {
            moveVehicle(&vehicles[i]);
        }
    }
}

void listVehicles(const Vehicle vehicles[], int count) {
    printf("Currently registered vehicles (%d total):\n", count);
    for (int i = 0; i < count; i++) {
        displayVehicleStatus(&vehicles[i]);
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;

    // Initialize some vehicles
    initializeVehicle(&vehicles[vehicleCount++], "Car", 5);
    initializeVehicle(&vehicles[vehicleCount++], "Bike", 3);
    initializeVehicle(&vehicles[vehicleCount++], "Truck", 2);

    // List vehicles before simulation
    listVehicles(vehicles, vehicleCount);

    // Start simulation for 5 time units
    printf("\n--- Starting Simulation ---\n");
    simulateVehicles(vehicles, vehicleCount, 5);

    // Display final status
    printf("\n--- Final Vehicle Status ---\n");
    listVehicles(vehicles, vehicleCount);

    // Random vehicle speed adjustment feature
    for (int i = 0; i < vehicleCount; i++) {
        int newSpeed = rand() % 10 + 1; // Random speed between 1 and 10
        vehicles[i].speed = newSpeed;
        printf("New speed for %s: %d\n", vehicles[i].name, vehicles[i].speed);
    }

    // Final status after speed adjustment
    printf("\n--- Vehicle Status After Speed Adjustment ---\n");
    listVehicles(vehicles, vehicleCount);

    return 0;
}