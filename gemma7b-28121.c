//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Vehicle {
    int x;
    int y;
    int direction;
    int speed;
} Vehicle;

Vehicle vehicle;

void moveVehicle(int direction, int speed) {
    switch (direction) {
        case 0:
            vehicle.x++;
            break;
        case 1:
            vehicle.y++;
            break;
        case 2:
            vehicle.x--;
            break;
        case 3:
            vehicle.y--;
            break;
    }

    vehicle.speed = speed;
}

void turnVehicle(int angle) {
    vehicle.direction += angle;
    if (vehicle.direction > MAX_TURN) {
        vehicle.direction = MAX_TURN;
    } else if (vehicle.direction < 0) {
        vehicle.direction = 0;
    }
}

int main() {
    vehicle.x = 0;
    vehicle.y = 0;
    vehicle.direction = 0;
    vehicle.speed = 0;

    srand(time(NULL));

    // Simulate remote control commands
    moveVehicle(rand() % 4, rand() % MAX_SPEED);
    turnVehicle(rand() % MAX_TURN);

    // Print vehicle's current position
    printf("X: %d, Y: %d, Direction: %d, Speed: %d\n", vehicle.x, vehicle.y, vehicle.direction, vehicle.speed);

    return 0;
}