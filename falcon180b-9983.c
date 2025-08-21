//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the remote control keys
#define KEY_UP 1
#define KEY_DOWN 2
#define KEY_LEFT 3
#define KEY_RIGHT 4
#define KEY_FORWARD 5
#define KEY_BACKWARD 6
#define KEY_STOP 7

// Define the maximum speed of the vehicle
#define MAX_SPEED 100

// Define the structure of the remote control vehicle
typedef struct {
    int x;
    int y;
    int speed;
} Vehicle;

// Initialize the remote control vehicle
void init_vehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = 0;
}

// Move the remote control vehicle
void move_vehicle(Vehicle *vehicle, int key) {
    switch (key) {
        case KEY_UP:
            vehicle->y -= 10;
            break;
        case KEY_DOWN:
            vehicle->y += 10;
            break;
        case KEY_LEFT:
            vehicle->x -= 10;
            break;
        case KEY_RIGHT:
            vehicle->x += 10;
            break;
        case KEY_FORWARD:
            vehicle->speed = MAX_SPEED;
            break;
        case KEY_BACKWARD:
            vehicle->speed = -MAX_SPEED;
            break;
        case KEY_STOP:
            vehicle->speed = 0;
            break;
        default:
            break;
    }
}

// Draw the remote control vehicle
void draw_vehicle(Vehicle *vehicle) {
    printf("Vehicle is at (%d, %d) with speed %d\n", vehicle->x, vehicle->y, vehicle->speed);
}

// Main function
int main() {
    srand(time(NULL));
    Vehicle vehicle;
    init_vehicle(&vehicle);
    int key;
    while (1) {
        key = rand() % 8;
        move_vehicle(&vehicle, key);
        draw_vehicle(&vehicle);
        usleep(100000);
    }
    return 0;
}