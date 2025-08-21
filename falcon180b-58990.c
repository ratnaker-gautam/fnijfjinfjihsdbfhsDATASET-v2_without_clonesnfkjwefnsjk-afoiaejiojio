//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the speed of the vehicle
#define SPEED 10

// Define the maximum distance the vehicle can travel
#define MAX_DISTANCE 500

// Define the maximum turning angle of the vehicle
#define MAX_ANGLE 45

// Define the structure of the vehicle
typedef struct {
    int x;
    int y;
    int angle;
    int distance;
} Vehicle;

// Initialize the vehicle
void init_vehicle(Vehicle* v) {
    v->x = 0;
    v->y = 0;
    v->angle = 0;
    v->distance = 0;
}

// Move the vehicle forward
void move_forward(Vehicle* v) {
    v->x += v->angle * SPEED;
    v->y += v->angle * SPEED;
    v->distance += SPEED;
}

// Turn the vehicle left
void turn_left(Vehicle* v) {
    v->angle -= 1;
    if (v->angle < 0) {
        v->angle = 359;
    }
}

// Turn the vehicle right
void turn_right(Vehicle* v) {
    v->angle += 1;
    if (v->angle > 359) {
        v->angle = 0;
    }
}

// Check if the vehicle has reached the destination
int is_destination_reached(Vehicle* v, int dest_x, int dest_y) {
    int dx = dest_x - v->x;
    int dy = dest_y - v->y;
    int d = dx * dx + dy * dy;
    return (d <= MAX_DISTANCE * MAX_DISTANCE);
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the vehicle
    Vehicle v;
    init_vehicle(&v);

    // Set the destination
    int dest_x = rand() % 800 + 1;
    int dest_y = rand() % 600 + 1;

    // Move the vehicle towards the destination
    while (!is_destination_reached(&v, dest_x, dest_y)) {
        move_forward(&v);

        // Randomly turn left or right
        if (rand() % 2 == 0) {
            turn_left(&v);
        } else {
            turn_right(&v);
        }
    }

    // Print the final position of the vehicle
    printf("The vehicle reached the destination at (%d, %d)\n", v.x, v.y);

    return 0;
}