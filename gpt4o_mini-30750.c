//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: grateful
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant (m^3 kg^-1 s^-2)

typedef struct {
    char name[20];
    double mass; // in kilograms
    double x;    // x coordinate
    double y;    // y coordinate
} CelestialBody;

// Function to calculate gravitational force
double calculate_gravity(CelestialBody body1, CelestialBody body2) {
    double distanceX = body2.x - body1.x;
    double distanceY = body2.y - body1.y;
    double distance = sqrt(distanceX * distanceX + distanceY * distanceY);

    if (distance == 0) {
        return 0; // Avoid division by zero
    }

    return (G * body1.mass * body2.mass) / (distance * distance);
}

// Function to display information
void display_info(CelestialBody body1, CelestialBody body2) {
    printf("Calculating gravitational force between:\n");
    printf("1. %s (Mass: %.2e kg, Position: (%.2f, %.2f))\n", body1.name, body1.mass, body1.x, body1.y);
    printf("2. %s (Mass: %.2e kg, Position: (%.2f, %.2f))\n\n", body2.name, body2.mass, body2.x, body2.y);
}

int main() {
    // Initialize celestial bodies with their respective properties
    CelestialBody earth = {"Earth", 5.972e24, 0, 0};
    CelestialBody moon = {"Moon", 7.34767309e22, 384400000, 0}; // Distance to moon in meters

    // Display information about bodies
    display_info(earth, moon);

    // Calculate the gravitational force
    double gravity = calculate_gravity(earth, moon);

    // Display the results of the gravitational calculation
    printf("The gravitational force between %s and %s is: %.2e N\n", earth.name, moon.name, gravity);
    
    // Additional Simulation
    double timeStep = 1; // seconds
    printf("\nSimulating the gravitational interactions over time...\n");

    for (int i = 1; i <= 5; ++i) {
        double force = calculate_gravity(earth, moon);
        double accelerationEarth = force / earth.mass;
        double accelerationMoon = force / moon.mass;

        // Update positions based on simplistic physics
        earth.x += accelerationEarth * timeStep * timeStep; 
        moon.x -= accelerationMoon * timeStep * timeStep; // moon moves towards earth

        printf("Time: %d seconds\n", i);
        printf("Earth position: (%.2f, %.2f) \n", earth.x, earth.y);
        printf("Moon position: (%.2f, %.2f) \n", moon.x, moon.y);
        printf("Gravitational Force: %.2e N\n\n", force);
    }

    printf("Thank you for witnessing this gravity simulation!\n");
    return 0;
}