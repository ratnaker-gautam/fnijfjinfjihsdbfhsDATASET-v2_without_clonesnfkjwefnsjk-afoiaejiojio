//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float position[2]; // x and y coordinates
    float speed;
    float direction; // angle in degrees
} Vehicle;

typedef struct {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount;
} VehicleManager;

void initializeVehicle(Vehicle* vehicle, const char* name, float speed, float x, float y) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->speed = speed;
    vehicle->position[0] = x;
    vehicle->position[1] = y;
    vehicle->direction = 0.0; // default facing right
}

void addVehicle(VehicleManager* manager, const char* name, float speed, float x, float y) {
    if (manager->vehicleCount >= MAX_VEHICLES) {
        printf("Cannot add more vehicles. Maximum limit reached.\n");
        return;
    }
    initializeVehicle(&manager->vehicles[manager->vehicleCount], name, speed, x, y);
    manager->vehicleCount++;
}

void updatePosition(Vehicle* vehicle, float timeElapsed) {
    float radians = vehicle->direction * (3.14159 / 180.0);
    vehicle->position[0] += vehicle->speed * timeElapsed * cos(radians);
    vehicle->position[1] += vehicle->speed * timeElapsed * sin(radians);
}

void changeDirection(Vehicle* vehicle, float angle) {
    vehicle->direction += angle;
    if (vehicle->direction < 0) vehicle->direction += 360;
    if (vehicle->direction >= 360) vehicle->direction -= 360;
}

void displayVehicles(const VehicleManager* manager) {
    printf("Currently managed vehicles:\n");
    for (int i = 0; i < manager->vehicleCount; i++) {
        Vehicle* v = &manager->vehicles[i];
        printf("Name: %s, Position: (%.2f, %.2f), Speed: %.2f, Direction: %.2f°\n", 
               v->name, v->position[0], v->position[1], v->speed, v->direction);
    }
}

void simulateMovement(VehicleManager* manager, float timeElapsed) {
    for (int i = 0; i < manager->vehicleCount; i++) {
        updatePosition(&manager->vehicles[i], timeElapsed);
    }
}

int main() {
    VehicleManager manager = { .vehicleCount = 0 };
    
    addVehicle(&manager, "Car1", 5.0, 0.0, 0.0);
    addVehicle(&manager, "Truck1", 3.0, 0.0, 1.0);
    
    displayVehicles(&manager);
    
    float timeElapsed = 1.0; // Simulate 1 second of movement
    simulateMovement(&manager, timeElapsed);
    
    printf("\nAfter 1 second of movement:\n");
    displayVehicles(&manager);
    
    // Changing direction for Car1
    changeDirection(&manager.vehicles[0], 45.0);
    simulateMovement(&manager, timeElapsed);
    
    printf("\nAfter Car1 turns 45 degrees and moves for 1 second:\n");
    displayVehicles(&manager);
    
    return 0;
}