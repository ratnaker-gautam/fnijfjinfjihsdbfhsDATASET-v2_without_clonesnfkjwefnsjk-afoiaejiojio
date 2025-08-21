//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 5
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int speed; // Speed in km/h
    float position; // Position in meters
    int battery; // Battery percentage
} RC_Vehicle;

void initVehicle(RC_Vehicle *vehicle, const char *name, int speed, int battery) {
    strncpy(vehicle->name, name, NAME_LENGTH);
    vehicle->speed = speed;
    vehicle->position = 0.0f;
    vehicle->battery = battery;
}

void displayVehicleStatus(const RC_Vehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Speed: %d km/h\n", vehicle->speed);
    printf("Position: %.2f meters\n", vehicle->position);
    printf("Battery: %d%%\n", vehicle->battery);
    printf("-------------------------\n");
}

void moveVehicle(RC_Vehicle *vehicle, float duration) {
    if (vehicle->battery > 0) {
        vehicle->position += vehicle->speed * (duration / 3600.0f); // Speed in meters
        vehicle->battery -= (int)(duration / 60.0f); // Drain battery by 1% every minute
        if (vehicle->battery < 0) vehicle->battery = 0;
    } else {
        printf("%s: Battery depleted! Please recharge.\n", vehicle->name);
    }
}

void rechargeVehicle(RC_Vehicle *vehicle) {
    vehicle->battery = 100;
    printf("%s: Recharged to 100%% battery.\n", vehicle->name);
}

void simulationStep(RC_Vehicle *vehicles, int vehicleCount, float duration) {
    for (int i = 0; i < vehicleCount; i++) {
        moveVehicle(&vehicles[i], duration);
        displayVehicleStatus(&vehicles[i]);
    }
}

int main() {
    RC_Vehicle vehicles[MAX_VEHICLES];

    // Initialize vehicles
    initVehicle(&vehicles[0], "Car", 40, 100);
    initVehicle(&vehicles[1], "Boat", 20, 80);
    initVehicle(&vehicles[2], "Drone", 60, 90);
    initVehicle(&vehicles[3], "Truck", 30, 75);
    initVehicle(&vehicles[4], "Bike", 50, 85);

    // Simulation parameters
    float simulationDuration = 120.0; // 2 minutes

    // Start simulation
    printf("Starting RC Vehicle Simulation...\n\n");
    simulationStep(vehicles, MAX_VEHICLES, simulationDuration);

    // Recharge all vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        rechargeVehicle(&vehicles[i]);
    }

    // Another simulation after recharge
    printf("\n\nStarting second simulation after recharge...\n\n");
    simulationStep(vehicles, MAX_VEHICLES, simulationDuration);

    printf("Simulation completed. Thank you for using the RC Vehicle Simulator!\n");
    return 0;
}