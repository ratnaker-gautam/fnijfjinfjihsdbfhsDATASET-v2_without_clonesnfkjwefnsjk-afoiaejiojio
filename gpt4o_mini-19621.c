//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 20

typedef enum {
    RC_CAR,
    RC_BOAT,
    RC_HELI
} VehicleType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    VehicleType type;
    int speed; // speed in km/h
    int direction; // direction in degrees
    int is_moving; // status
} RC_Vehicle;

void initializeVehicle(RC_Vehicle* vehicle, const char* name, VehicleType type, int speed) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH - 1);
    vehicle->type = type;
    vehicle->speed = speed;
    vehicle->direction = 0; // Default direction
    vehicle->is_moving = 0; // Initially not moving
}

void startVehicle(RC_Vehicle* vehicle) {
    vehicle->is_moving = 1;
    printf("%s started moving at speed %d km/h towards %d degrees.\n", vehicle->name, vehicle->speed, vehicle->direction);
}

void stopVehicle(RC_Vehicle* vehicle) {
    vehicle->is_moving = 0;
    printf("%s has stopped.\n", vehicle->name);
}

void setSpeed(RC_Vehicle* vehicle, int speed) {
    vehicle->speed = speed;
    printf("%s speed set to %d km/h.\n", vehicle->name, vehicle->speed);
}

void setDirection(RC_Vehicle* vehicle, int direction) {
    vehicle->direction = direction % 360; // Normalize to 0-359 degrees
    printf("%s direction set to %d degrees.\n", vehicle->name, vehicle->direction);
}

void displayVehicleStatus(RC_Vehicle* vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Vehicle Type: %s\n", vehicle->type == RC_CAR ? "Car" :
                                vehicle->type == RC_BOAT ? "Boat" : "Helicopter");
    printf("Speed: %d km/h\n", vehicle->speed);
    printf("Direction: %d degrees\n", vehicle->direction);
    printf("Status: %s\n\n", vehicle->is_moving ? "Moving" : "Stopped");
}

void simulateVehicles(RC_Vehicle* vehicles, int count) {
    for (int i = 0; i < count; ++i) {
        displayVehicleStatus(&vehicles[i]);
        if (vehicles[i].is_moving) {
            printf("%s is traveling...\n", vehicles[i].name);
            sleep(1); // Simulate some travel time
        }
    }
}

int main() {
    RC_Vehicle vehicles[MAX_VEHICLES];

    // Initialize vehicles
    initializeVehicle(&vehicles[0], "Car1", RC_CAR, 60);
    initializeVehicle(&vehicles[1], "Boat1", RC_BOAT, 30);
    initializeVehicle(&vehicles[2], "Heli1", RC_HELI, 120);
    
    // Control vehicles
    startVehicle(&vehicles[0]);
    setDirection(&vehicles[0], 90);
    
    startVehicle(&vehicles[1]);
    setDirection(&vehicles[1], 270);
    setSpeed(&vehicles[1], 35);

    // Simulate for a few seconds
    for (int i = 0; i < 5; ++i) {
        simulateVehicles(vehicles, 3);
        printf("--------\n");
    }

    // Stop vehicles
    stopVehicle(&vehicles[0]);
    stopVehicle(&vehicles[1]);

    return 0;
}