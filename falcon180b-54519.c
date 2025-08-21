//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define the struct for the remote control vehicle
typedef struct {
    int x;
    int y;
    int speed;
} Vehicle;

// Function to move the vehicle
void move(Vehicle* v, int dx, int dy, int ds) {
    v->x += dx;
    v->y += dy;
    v->speed += ds;
}

// Function to turn the vehicle
void turn(Vehicle* v, int angle) {
    v->speed += angle;
}

// Function to stop the vehicle
void stop(Vehicle* v) {
    v->speed = 0;
}

int main() {
    // Initialize the vehicle
    Vehicle vehicle = {0, 0, 0};

    // Define the remote control commands
    int commands[] = {1, 0, 2, 3};

    // Loop through the commands
    for (int i = 0; i < sizeof(commands)/sizeof(int); i++) {
        // Move the vehicle
        move(&vehicle, 0, 0, commands[i]);

        // Turn the vehicle
        turn(&vehicle, commands[i]);

        // Stop the vehicle
        stop(&vehicle);

        // Print the vehicle's position
        printf("Vehicle position: x=%d, y=%d, speed=%d\n", vehicle.x, vehicle.y, vehicle.speed);
    }

    return 0;
}