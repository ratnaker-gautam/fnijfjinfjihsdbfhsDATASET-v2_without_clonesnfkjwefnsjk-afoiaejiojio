//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10 // Maximum speed of the vehicle
#define MIN_SPEED 1 // Minimum speed of the vehicle
#define ACCELERATION 1 // Acceleration of the vehicle
#define DECELERATION 1 // Deceleration of the vehicle
#define TURN_RATE 10 // Turn rate of the vehicle
#define SENSOR_RANGE 5 // Range of the sensors

// Define the structure of the vehicle
typedef struct {
    int x, y; // Position of the vehicle
    int speed; // Speed of the vehicle
    int direction; // Direction of the vehicle (0 = forward, 1 = backward)
} Vehicle;

// Initialize the vehicle
void init_vehicle(Vehicle* v) {
    v->x = 0;
    v->y = 0;
    v->speed = MIN_SPEED;
    v->direction = 0;
}

// Move the vehicle
void move_vehicle(Vehicle* v) {
    if (v->speed < MAX_SPEED) {
        v->speed += ACCELERATION;
    } else if (v->speed > MIN_SPEED) {
        v->speed -= DECELERATION;
    }
    if (v->direction == 0) {
        v->y += v->speed;
    } else {
        v->y -= v->speed;
    }
}

// Turn the vehicle
void turn_vehicle(Vehicle* v, int direction) {
    v->direction = direction;
}

// Check if the vehicle is within the sensor range
int is_within_range(Vehicle* v) {
    return (v->y >= 0 && v->y <= 20);
}

// Check if the vehicle is at the destination
int is_at_destination(Vehicle* v) {
    return (v->y == 20);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    Vehicle v;
    init_vehicle(&v); // Initialize the vehicle
    int destination = rand() % 21; // Generate a random destination
    while (!is_at_destination(&v)) { // Move the vehicle until it reaches the destination
        move_vehicle(&v);
        if (is_within_range(&v)) { // Check if the vehicle is within the sensor range
            printf("Sensor reading: %d\n", v.y); // Print the sensor reading
        }
    }
    printf("Vehicle has reached destination %d\n", destination); // Print a message when the vehicle reaches the destination
    return 0;
}