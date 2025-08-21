//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

typedef struct {
    float x;
    float y;
    float speed;
    float direction; // in degrees
} RemoteControlVehicle;

void initVehicle(RemoteControlVehicle *vehicle) {
    vehicle->x = 0.0;
    vehicle->y = 0.0;
    vehicle->speed = 0.0;
    vehicle->direction = 0.0; // facing right (0 degrees)
}

void printStatus(RemoteControlVehicle *vehicle) {
    printf("Vehicle Status:\n");
    printf("Position: (%.2f, %.2f)\n", vehicle->x, vehicle->y);
    printf("Speed: %.2f\n", vehicle->speed);
    printf("Direction: %.2f degrees\n", vehicle->direction);
    printf("\n");
}

void setSpeed(RemoteControlVehicle *vehicle, float speed) {
    vehicle->speed = speed;
}

void turn(RemoteControlVehicle *vehicle, float angle) {
    vehicle->direction += angle;
    if (vehicle->direction >= 360.0) {
        vehicle->direction -= 360.0;
    } else if (vehicle->direction < 0.0) {
        vehicle->direction += 360.0;
    }
}

void move(RemoteControlVehicle *vehicle) {
    float radians = vehicle->direction * (3.14159 / 180.0);
    vehicle->x += vehicle->speed * cos(radians);
    vehicle->y += vehicle->speed * sin(radians);
}

void simulateMovement(RemoteControlVehicle *vehicle, int duration, float interval) {
    printf("Starting vehicle simulation...\n");
    int steps = duration / interval;
    for (int i = 0; i < steps; i++) {
        move(vehicle);
        printStatus(vehicle);
        sleep(interval);
    }
}

int main() {
    RemoteControlVehicle myVehicle;
    initVehicle(&myVehicle);

    setSpeed(&myVehicle, 1.0); // Set speed to 1.0 units per time interval
    turn(&myVehicle, 45.0); // Turn 45 degrees to the right

    // Simulate movement for 10 seconds with an update every second
    simulateMovement(&myVehicle, 10, 1);

    // Change speed and direction
    setSpeed(&myVehicle, 0.5); // Slow down to 0.5 units per time interval
    turn(&myVehicle, -90.0); // Turn 90 degrees to the left

    // Continue simulation for another 5 seconds
    simulateMovement(&myVehicle, 5, 1);

    printf("Final Status:\n");
    printStatus(&myVehicle);

    return 0;
}