//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: recursive
#include <stdio.h>
#include <math.h>

// Define constants
const double GRAVITY_CONSTANT = 6.67408e-11;
const double PLANET_MASS = 5.972e24;
const double PLANET_RADIUS = 6.3781e6;

// Define function prototypes
double calculate_distance(double position_x, double position_y);
double calculate_force(double distance);

// Define main function
int main() {
    // Define variables
    double position_x = 0.0;
    double position_y = 0.0;
    double force = 0.0;
    double distance;

    // Calculate force using recursive function
    distance = calculate_distance(position_x, position_y);
    force = calculate_force(distance);

    // Print results
    printf("Distance: %f\n", distance);
    printf("Force: %f\n", force);

    return 0;
}

// Recursive function to calculate distance
double calculate_distance(double position_x, double position_y) {
    // Base case: if position_x and position_y are both 0, return 0
    if (position_x == 0.0 && position_y == 0.0) {
        return 0.0;
    }
    
    // Calculate distance using Pythagorean theorem
    double distance = sqrt(pow(position_x, 2) + pow(position_y, 2));

    // Recursively call the function for the next position
    return calculate_distance(position_x - 1.0, position_y) + calculate_distance(position_x, position_y - 1.0) + calculate_distance(position_x - 1.0, position_y - 1.0);
}

// Recursive function to calculate force
double calculate_force(double distance) {
    // Base case: if distance is 0, return 0
    if (distance == 0.0) {
        return 0.0;
    }
    
    // Calculate force using Newton's law of universal gravitation
    double force = -GRAVITY_CONSTANT * PLANET_MASS / distance * (distance - PLANET_RADIUS);

    // Recursively call the function for the next distance
    return calculate_force(distance - 1.0);
}