//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the speed of the remote control vehicle
#define SPEED 5

// Define the number of directions the remote control vehicle can move
#define NUM_DIRECTIONS 4

// Define the delay time for each movement
#define DELAY_TIME 100000

// Define the directions
enum {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT = 3
};

// Define the remote control vehicle
struct rc_vehicle {
    int x;
    int y;
    int direction;
};

// Function to initialize the remote control vehicle
void init_vehicle(struct rc_vehicle* vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->direction = UP;
}

// Function to move the remote control vehicle
void move_vehicle(struct rc_vehicle* vehicle, int direction) {
    switch (direction) {
        case UP:
            vehicle->y -= SPEED;
            break;
        case DOWN:
            vehicle->y += SPEED;
            break;
        case LEFT:
            vehicle->x -= SPEED;
            break;
        case RIGHT:
            vehicle->x += SPEED;
            break;
    }
}

// Function to display the remote control vehicle
void display_vehicle(struct rc_vehicle* vehicle) {
    printf("Vehicle is at (%d, %d) facing %d\n", vehicle->x, vehicle->y, vehicle->direction);
}

// Function to turn the remote control vehicle
void turn_vehicle(struct rc_vehicle* vehicle, int direction) {
    if (direction == LEFT) {
        vehicle->direction = (vehicle->direction + 1) % NUM_DIRECTIONS;
    } else if (direction == RIGHT) {
        vehicle->direction = (vehicle->direction - 1 + NUM_DIRECTIONS) % NUM_DIRECTIONS;
    }
}

// Function to simulate the remote control vehicle
void simulate_vehicle(struct rc_vehicle* vehicle, int num_moves) {
    srand(time(NULL));
    for (int i = 0; i < num_moves; i++) {
        int direction = rand() % NUM_DIRECTIONS;
        move_vehicle(vehicle, direction);
        usleep(DELAY_TIME);
    }
}

int main() {
    struct rc_vehicle vehicle;
    init_vehicle(&vehicle);
    printf("Vehicle initialized at (0, 0) facing UP\n");
    simulate_vehicle(&vehicle, 10);
    display_vehicle(&vehicle);
    return 0;
}