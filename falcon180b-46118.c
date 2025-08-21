//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define the structure for the remote control vehicle
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} RemoteControlVehicle;

// Function to initialize the remote control vehicle
RemoteControlVehicle initializeVehicle(int x, int y, int speed, int direction) {
    RemoteControlVehicle vehicle;
    vehicle.x = x;
    vehicle.y = y;
    vehicle.speed = speed;
    vehicle.direction = direction;
    return vehicle;
}

// Function to move the remote control vehicle
void moveVehicle(RemoteControlVehicle* vehicle, int dx, int dy) {
    int newX = vehicle->x + dx;
    int newY = vehicle->y + dy;
    printf("Moving vehicle to (%d, %d)\n", newX, newY);
    vehicle->x = newX;
    vehicle->y = newY;
}

// Function to turn the remote control vehicle
void turnVehicle(RemoteControlVehicle* vehicle, int angle) {
    int newDirection = (vehicle->direction + angle) % 360;
    printf("Turning vehicle to direction %d\n", newDirection);
    vehicle->direction = newDirection;
}

// Function to change the speed of the remote control vehicle
void changeSpeed(RemoteControlVehicle* vehicle, int speed) {
    printf("Changing speed to %d\n", speed);
    vehicle->speed = speed;
}

int main() {
    // Initialize the remote control vehicle
    RemoteControlVehicle vehicle = initializeVehicle(0, 0, 10, 0);

    // Move the remote control vehicle
    moveVehicle(&vehicle, 10, 0);
    moveVehicle(&vehicle, 0, 10);

    // Turn the remote control vehicle
    turnVehicle(&vehicle, 90);

    // Change the speed of the remote control vehicle
    changeSpeed(&vehicle, 20);

    return 0;
}