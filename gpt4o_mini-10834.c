//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant

// Structure to represent a celestial body
typedef struct {
    char name[50];
    double mass; // in kilograms
    double radius; // in meters
    double position[3]; // position in 3D space (x, y, z)
} CelestialBody;

// Function to calculate the gravitational force between two bodies
void calculateGravitationalForce(CelestialBody *body1, CelestialBody *body2, double force[3]) {
    double dx = body2->position[0] - body1->position[0];
    double dy = body2->position[1] - body1->position[1];
    double dz = body2->position[2] - body1->position[2];
    double distanceSquared = dx * dx + dy * dy + dz * dz;
    double distance = sqrt(distanceSquared);
    
    // Calculate force magnitude
    double forceMagnitude = (G * body1->mass * body2->mass) / distanceSquared;
    
    // Calculate force components
    force[0] = forceMagnitude * (dx / distance);
    force[1] = forceMagnitude * (dy / distance);
    force[2] = forceMagnitude * (dz / distance);
}

// Function to update the position of a body based on the gravitational force applied
void updateBodyPosition(CelestialBody *body, double force[3], double timeStep) {
    // Assuming a mass of 1 kg for the minimal code structure to simplify the calculations
    double acceleration[3];
    for(int i = 0; i < 3; i++) {
        acceleration[i] = force[i] / body->mass; // F = ma => a = F/m
        body->position[i] += acceleration[i] * timeStep; // Update position
    }
}

// Function to print body information
void printBodyInfo(CelestialBody body) {
    printf("----- Celestial Body Info -----\n");
    printf("Name: %s\n", body.name);
    printf("Mass: %.2e kg\n", body.mass);
    printf("Radius: %.2f m\n", body.radius);
    printf("Position: (%.2f, %.2f, %.2f)\n", body.position[0], body.position[1], body.position[2]);
}

int main() {
    // Create celestial bodies
    CelestialBody earth = {"Earth", 5.972e24, 6371000, {0.0, 0.0, 0.0}};
    CelestialBody moon = {"Moon", 7.348e22, 1737100, {384400000.0, 0.0, 0.0}};
    
    // Time simulation parameters
    double timeStep = 1.0; // seconds
    double simulationTime = 3600.0; // one hour
    int steps = (int)(simulationTime / timeStep);
    
    // Simulate the gravitational interaction
    for(int step = 0; step < steps; step++) {
        double force[3] = {0.0, 0.0, 0.0};
        
        // Calculate gravitational force between Earth and Moon
        calculateGravitationalForce(&earth, &moon, force);
        
        // Update positions for both Earth and Moon based on the calculated force
        updateBodyPosition(&earth, force, timeStep);
        updateBodyPosition(&moon, force, timeStep);
    }
    
    // Print final positions
    printBodyInfo(earth);
    printBodyInfo(moon);
    
    return 0;
}