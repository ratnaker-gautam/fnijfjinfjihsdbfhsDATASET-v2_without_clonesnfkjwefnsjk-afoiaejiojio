//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 50

typedef enum {
    IDLE,
    MOVING,
    STOPPED
} VehicleState;

typedef struct {
    char name[NAME_LENGTH];
    VehicleState state;
    float speed; // Speed in km/h
    float distance; // Distance covered in km
} RemoteControlVehicle;

RemoteControlVehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

void addVehicle(const char* name) {
    if (vehicleCount < MAX_VEHICLES) {
        strncpy(vehicles[vehicleCount].name, name, NAME_LENGTH);
        vehicles[vehicleCount].state = IDLE;
        vehicles[vehicleCount].speed = 0.0;
        vehicles[vehicleCount].distance = 0.0;
        vehicleCount++;
        printf("Vehicle '%s' added.\n", name);
    } else {
        printf("Cannot add more vehicles, limit reached.\n");
    }
}

void startVehicle(int index, float speed) {
    if (index >= 0 && index < vehicleCount) {
        vehicles[index].state = MOVING;
        vehicles[index].speed = speed;
        printf("Vehicle '%s' is now moving at %.2f km/h.\n", vehicles[index].name, speed);
    } else {
        printf("Invalid vehicle index.\n");
    }
}

void stopVehicle(int index) {
    if (index >= 0 && index < vehicleCount) {
        vehicles[index].state = STOPPED;
        vehicles[index].speed = 0.0;
        printf("Vehicle '%s' has stopped.\n", vehicles[index].name);
    } else {
        printf("Invalid vehicle index.\n");
    }
}

void updateDistance(int index, float time) {
    if (index >= 0 && index < vehicleCount) {
        if (vehicles[index].state == MOVING) {
            vehicles[index].distance += (vehicles[index].speed / 3600.0) * time; // Convert time to hours
            printf("Vehicle '%s' has covered %.2f km.\n", vehicles[index].name, vehicles[index].distance);
        } else {
            printf("Vehicle '%s' is not moving.\n", vehicles[index].name);
        }
    } else {
        printf("Invalid vehicle index.\n");
    }
}

void printVehicleStatus(int index) {
    if (index >= 0 && index < vehicleCount) {
        printf("Vehicle: %s\n", vehicles[index].name);
        printf("State: %s\n", vehicles[index].state == MOVING ? "Moving" : (vehicles[index].state == STOPPED ? "Stopped" : "Idle"));
        printf("Speed: %.2f km/h\n", vehicles[index].speed);
        printf("Distance: %.2f km\n", vehicles[index].distance);
    } else {
        printf("Invalid vehicle index.\n");
    }
}

void displayAllVehicles() {
    for (int i = 0; i < vehicleCount; i++) {
        printVehicleStatus(i);
        printf("---------------------------\n");
    }
}

int main() {
    addVehicle("Car");
    addVehicle("Truck");
    addVehicle("Drone");
    
    startVehicle(0, 60.0); // Start Car at 60 km/h
    startVehicle(1, 45.0); // Start Truck at 45 km/h
    sleep(2); // Simulate 2 seconds passing
    updateDistance(0, 2); // Update distance for Car
    updateDistance(1, 2); // Update distance for Truck
    
    stopVehicle(0); // Stop Car
    startVehicle(2, 20.0); // Start Drone at 20 km/h
    sleep(2); // Simulate 2 seconds passing
    updateDistance(2, 2); // Update distance for Drone
    
    displayAllVehicles();
    
    return 0;
}