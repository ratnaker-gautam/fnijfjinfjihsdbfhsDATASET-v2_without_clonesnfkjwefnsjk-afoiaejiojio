//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <time.h>

// Constants
const int WHEEL_RADIUS = 2;
const int STEERING_ANGLE_LIMIT = 30;

// Structure to represent the vehicle
typedef struct {
    int x_position;
    int y_position;
    int speed;
    int steering_angle;
} Vehicle;

// Function to move the vehicle
void move(Vehicle* v) {
    int dx = v->speed * cos(v->steering_angle);
    int dy = v->speed * sin(v->steering_angle);
    v->x_position += dx;
    v->y_position += dy;
}

// Function to simulate steering
void steer(Vehicle* v, int delta_angle) {
    v->steering_angle += delta_angle;
    if (v->steering_angle > STEERING_ANGLE_LIMIT) {
        v->steering_angle = STEERING_ANGLE_LIMIT;
    }
    if (v->steering_angle < -STEERING_ANGLE_LIMIT) {
        v->steering_angle = -STEERING_ANGLE_LIMIT;
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator

    // Create a vehicle object
    Vehicle v = {0, 0, 0, 0};

    // Simulate movement for 10 seconds
    for (int i = 0; i < 1000; i++) {
        int delta_angle = rand() % 30 - 15; // Random steering angle between -15 and 15 degrees
        move(&v);
        steer(&v, delta_angle);
    }

    // Print the final position of the vehicle
    printf("Final position: (%d, %d)\n", v.x_position, v.y_position);

    return 0;
}