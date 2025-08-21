//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define vehicle structure
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Vehicle;

// Function to move vehicle
void moveVehicle(Vehicle* vehicle, int dx, int dy) {
    vehicle->x += dx;
    vehicle->y += dy;
}

// Function to turn vehicle
void turnVehicle(Vehicle* vehicle, int angle) {
    vehicle->direction += angle;
}

// Function to accelerate vehicle
void accelerateVehicle(Vehicle* vehicle, int speed) {
    vehicle->speed += speed;
}

// Function to brake vehicle
void brakeVehicle(Vehicle* vehicle, int speed) {
    vehicle->speed -= speed;
}

// Function to display vehicle
void displayVehicle(Vehicle* vehicle) {
    printf("Vehicle at (%d, %d) facing %d degrees with speed %d\n", vehicle->x, vehicle->y, vehicle->direction, vehicle->speed);
}

// Function to simulate remote control commands
void simulateRemoteControl(Vehicle* vehicle) {
    // Move forward
    moveVehicle(vehicle, 0, 10);

    // Turn right
    turnVehicle(vehicle, 90);

    // Accelerate
    accelerateVehicle(vehicle, 5);

    // Brake
    brakeVehicle(vehicle, 10);
}

int main() {
    // Initialize vehicle
    Vehicle vehicle = {0, 0, 0, 0};

    // Simulate remote control commands
    simulateRemoteControl(&vehicle);

    // Display vehicle status
    displayVehicle(&vehicle);

    return 0;
}