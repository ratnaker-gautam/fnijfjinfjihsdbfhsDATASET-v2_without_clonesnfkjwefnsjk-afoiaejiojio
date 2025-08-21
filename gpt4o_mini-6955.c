//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 5
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float speed;
    float battery;
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, NAME_LENGTH - 1);
    vehicle->speed = 0.0f;
    vehicle->battery = 100.0f; // Battery starts fully charged
}

void displayVehicleStatus(RemoteControlVehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Speed: %.2f km/h\n", vehicle->speed);
    printf("Battery: %.2f%%\n", vehicle->battery);
}

void setSpeed(RemoteControlVehicle *vehicle, float speed) {
    if (speed < 0) {
        printf("%s: Speed cannot be negative!\n", vehicle->name);
    } else if (speed > 100) {
        printf("%s: Speed is capped at 100 km/h!\n", vehicle->name);
        vehicle->speed = 100;
    } else {
        vehicle->speed = speed;
        printf("%s is now moving at %.2f km/h.\n", vehicle->name, speed);
    }
}

void drainBattery(RemoteControlVehicle *vehicle) {
    if (vehicle->speed > 0) {
        vehicle->battery -= vehicle->speed * 0.1; // Drain battery based on speed
        if (vehicle->battery < 0) {
            vehicle->battery = 0;
            printf("%s has run out of battery!\n", vehicle->name);
            vehicle->speed = 0; // Stop the vehicle if battery is 0
        }
    }
}

void rechargeBattery(RemoteControlVehicle *vehicle, float amount) {
    vehicle->battery += amount;
    if (vehicle->battery > 100) {
        vehicle->battery = 100;
        printf("%s is now fully charged!\n", vehicle->name);
    } else {
        printf("%s has been recharged. Current battery: %.2f%%\n", vehicle->name, vehicle->battery);
    }
}

void simulateVehicle(RemoteControlVehicle *vehicle) {
    for (int i = 0; i < 10; i++) { // Simulating for 10 time units
        printf("\nTime unit %d:\n", i + 1);
        displayVehicleStatus(vehicle);
        drainBattery(vehicle);
        sleep(1); // Pause for a second to simulate time passing
    }
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    
    // Initializing the vehicles
    initializeVehicle(&vehicles[0], "Speedster");
    initializeVehicle(&vehicles[1], "Thunderbolt");
    initializeVehicle(&vehicles[2], "Rover");
    
    // Setting speeds for the demonstration
    setSpeed(&vehicles[0], 50);
    setSpeed(&vehicles[1], 120); // Test speed cap
    setSpeed(&vehicles[2], 30);
    
    // Simulating each vehicle
    for (int i = 0; i < 3; i++) {
        printf("\nStarting simulation for %s...\n", vehicles[i].name);
        simulateVehicle(&vehicles[i]);
        rechargeBattery(&vehicles[i], 20); // Recharge after simulation
    }
    
    printf("\nAll simulations completed. Thank you for using the Remote Control Vehicle Simulation!\n");
    return 0;
}