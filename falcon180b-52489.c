//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define TURN_RADIUS 50
#define MOVE_DISTANCE 10

// Define the structure for the remote control vehicle
typedef struct {
    int x, y;
    int speed;
    int direction;
} Vehicle;

// Initialize the remote control vehicle
void init_vehicle(Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = MIN_SPEED;
    vehicle->direction = 0;
}

// Move the remote control vehicle forward
void move_forward(Vehicle *vehicle) {
    vehicle->x += vehicle->speed * cos(vehicle->direction);
    vehicle->y += vehicle->speed * sin(vehicle->direction);
}

// Turn the remote control vehicle left or right
void turn_left(Vehicle *vehicle) {
    vehicle->direction -= TURN_RADIUS;
}

void turn_right(Vehicle *vehicle) {
    vehicle->direction += TURN_RADIUS;
}

// Main function for the remote control vehicle simulation
int main() {
    srand(time(NULL));

    // Initialize the remote control vehicle
    Vehicle vehicle;
    init_vehicle(&vehicle);

    // Simulate the remote control vehicle moving forward
    int i;
    for (i = 0; i < 10; i++) {
        move_forward(&vehicle);
        printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);
        sleep(1);
    }

    // Simulate the remote control vehicle turning left
    turn_left(&vehicle);
    printf("Vehicle turned left.\n");
    sleep(1);

    // Simulate the remote control vehicle turning right
    turn_right(&vehicle);
    printf("Vehicle turned right.\n");
    sleep(1);

    // Simulate the remote control vehicle moving backward
    vehicle.speed = -MAX_SPEED;
    for (i = 0; i < 10; i++) {
        move_forward(&vehicle);
        printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);
        sleep(1);
    }

    return 0;
}