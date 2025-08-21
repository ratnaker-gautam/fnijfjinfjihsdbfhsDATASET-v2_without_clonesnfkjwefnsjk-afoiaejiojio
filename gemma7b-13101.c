//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle {
    int x, y, facing, speed, rotation;
} Vehicle;

Vehicle vehicle;

void initializeVehicle() {
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.facing = 0;
    vehicle.speed = 0;
    vehicle.rotation = 0;
}

void moveVehicle(int direction, int power) {
    switch (direction) {
        case 0:
            vehicle.speed = power;
            break;
        case 1:
            vehicle.speed = power;
            vehicle.facing = 90;
            break;
        case 2:
            vehicle.speed = power;
            vehicle.facing = 180;
            break;
        case 3:
            vehicle.speed = power;
            vehicle.facing = 270;
            break;
    }
}

void rotateVehicle(int angle) {
    vehicle.rotation = angle;
}

int main() {
    initializeVehicle();

    // Simulate remote control vehicle movement
    moveVehicle(1, 5);
    rotateVehicle(20);
    moveVehicle(0, 3);
    rotateVehicle(-10);
    moveVehicle(2, 2);

    // Print vehicle position and orientation
    printf("X: %d, Y: %d, Facing: %d\n", vehicle.x, vehicle.y, vehicle.facing);

    return 0;
}