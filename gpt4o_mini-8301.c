//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 5

// Vehicle types
typedef enum {
    QUADCOPTER,
    ROVER,
    SUBMARINE,
    FLYING_CAR,
    HOVERBOARD
} VehicleType;

// Structure to represent a remote control vehicle
typedef struct {
    int id;
    VehicleType type;
    float speed;  // Speed in m/s
    float battery; // Battery percentage
    int position[3]; // x, y, z coordinates
} Vehicle;

// Function prototypes
void initializeVehicles(Vehicle vehicles[], int num);
void displayVehicleStatus(Vehicle vehicle);
void moveVehicle(Vehicle* vehicle);
void rechargeBattery(Vehicle* vehicle);
void simulateVehicles(Vehicle vehicles[], int num, int duration);

int main() {
    srand(time(0)); // Seed the random number generator

    Vehicle vehicles[MAX_VEHICLES];
    initializeVehicles(vehicles, MAX_VEHICLES);
    
    int simulationDuration = 60; // Simulate for 60 seconds
    simulateVehicles(vehicles, MAX_VEHICLES, simulationDuration);
    
    return 0;
}

void initializeVehicles(Vehicle vehicles[], int num) {
    for (int i = 0; i < num; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].type = rand() % 5; // Random type
        vehicles[i].speed = (rand() % 100) / 10.0 + 1; // Speed between 1.0 and 10.0 m/s
        vehicles[i].battery = 100.0; // Start with full battery
        vehicles[i].position[0] = rand() % 100; // Random x position
        vehicles[i].position[1] = rand() % 100; // Random y position
        vehicles[i].position[2] = (vehicles[i].type == SUBMARINE) ? -1 * (rand() % 50) : 0; // z position for submarines
    }
}

void displayVehicleStatus(Vehicle vehicle) {
    const char* typeNames[] = {"Quadcopter", "Rover", "Submarine", "Flying Car", "Hoverboard"};
    printf("Vehicle ID: %d\n", vehicle.id);
    printf("Type: %s\n", typeNames[vehicle.type]);
    printf("Speed: %.2f m/s\n", vehicle.speed);
    printf("Battery: %.2f%%\n", vehicle.battery);
    printf("Position: (%d, %d, %d)\n", vehicle.position[0], vehicle.position[1], vehicle.position[2]);
    printf("-------------------------\n");
}

void moveVehicle(Vehicle* vehicle) {
    if (vehicle->battery > 0) {
        // Update position based on speed
        vehicle->position[0] += (int)(vehicle->speed * 0.1);
        vehicle->position[1] += (int)(vehicle->speed * 0.1);
        vehicle->position[2] += (int)(vehicle->speed * 0.1) * (vehicle->type == SUBMARINE ? -1 : 1);
        vehicle->battery -= 0.5; // Consume battery
    } else {
        printf("Vehicle ID %d is out of battery and cannot move!\n", vehicle->id);
    }
}

void rechargeBattery(Vehicle* vehicle) {
    vehicle->battery = 100.0; // Recharge battery
    printf("Vehicle ID %d recharged to 100%% battery.\n", vehicle->id);
}

void simulateVehicles(Vehicle vehicles[], int num, int duration) {
    for (int t = 0; t < duration; t++) {
        printf("Time: %d seconds\n", t);
        for (int i = 0; i < num; i++) {
            printf("Simulating Vehicle ID %d...\n", vehicles[i].id);
            moveVehicle(&vehicles[i]);
            displayVehicleStatus(vehicles[i]);
            
            if (vehicles[i].battery < 20.0) {
                printf("Warning: Vehicle ID %d battery low!...\n", vehicles[i].id);
                rechargeBattery(&vehicles[i]); // Recharge when battery is low
            }
            usleep(500000); // Sleep for 0.5 seconds to simulate real-time
        }
        printf("=====================\n");
    }
}