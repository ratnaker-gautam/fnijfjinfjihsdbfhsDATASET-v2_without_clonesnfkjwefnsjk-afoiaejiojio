//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the maximum speed and acceleration of the vehicle
#define MAX_SPEED 10
#define ACCELERATION 0.5

// Define the initial position and velocity of the vehicle
#define INITIAL_X 0
#define INITIAL_Y 0
#define INITIAL_SPEED 0

// Define the time step for the simulation
#define TIME_STEP 0.01

// Define the simulation time in seconds
#define SIMULATION_TIME 5

// Define the number of steps in the simulation
#define NUM_STEPS (SIMULATION_TIME / TIME_STEP)

// Define the vehicle class
typedef struct {
    double x; // position in x-axis
    double y; // position in y-axis
    double speed; // speed of the vehicle in m/s
} Vehicle;

// Initialize the vehicle with the given position, speed, and direction
void initializeVehicle(Vehicle* vehicle, double x, double y, double speed, double direction) {
    vehicle->x = x;
    vehicle->y = y;
    vehicle->speed = speed;
}

// Update the position of the vehicle based on its current speed and direction
void updatePosition(Vehicle* vehicle, double direction) {
    vehicle->x += vehicle->speed * cos(direction) * TIME_STEP;
    vehicle->y += vehicle->speed * sin(direction) * TIME_STEP;
}

// Simulate the motion of the vehicle for the given number of steps
void simulateVehicle(Vehicle* vehicle, int numSteps) {
    for (int i = 0; i < numSteps; i++) {
        updatePosition(vehicle, vehicle->speed);
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the vehicle with the initial position, speed, and direction
    Vehicle vehicle;
    initializeVehicle(&vehicle, INITIAL_X, INITIAL_Y, INITIAL_SPEED, rand() % 360);

    // Simulate the motion of the vehicle for the given number of steps
    simulateVehicle(&vehicle, NUM_STEPS);

    // Print the final position of the vehicle
    printf("Final position of the vehicle: (%.2f, %.2f)\n", vehicle.x, vehicle.y);

    return 0;
}