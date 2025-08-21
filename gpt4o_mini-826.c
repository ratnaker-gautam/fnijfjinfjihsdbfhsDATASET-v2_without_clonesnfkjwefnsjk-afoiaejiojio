//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: high level of detail
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step for simulation
#define NUM_STEPS 100 // Number of steps for simulation

typedef struct {
    double mass; // Mass of the planet in kg
    double x;    // X position of the planet in meters
    double y;    // Y position of the planet in meters
    double vx;   // Velocity in the x direction in m/s
    double vy;   // Velocity in the y direction in m/s
} Planet;

// Function to calculate the distance between two planets
double calculateDistance(Planet *p1, Planet *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

// Function to calculate gravitational force
void calculateGravitationalForce(Planet *p1, Planet *p2, double *fx, double *fy) {
    double distance = calculateDistance(p1, p2);
    if (distance == 0) {
        *fx = 0;
        *fy = 0;
        return;
    }
    double force = G * (p1->mass * p2->mass) / (distance * distance);
    *fx = force * (p2->x - p1->x) / distance;
    *fy = force * (p2->y - p1->y) / distance;
}

// Function to update velocity and position of the planets
void updatePlanet(Planet *p, double fx, double fy) {
    // Update velocities
    p->vx += fx / p->mass * TIME_STEP;
    p->vy += fy / p->mass * TIME_STEP;

    // Update positions
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

// Function to print the current state of the planets
void printPlanetsState(Planet *p1, Planet *p2, int step) {
    printf("Step %d: \n", step);
    printf("Planet 1: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n", p1->x, p1->y, p1->vx, p1->vy);
    printf("Planet 2: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n", p2->x, p2->y, p2->vx, p2->vy);
    printf("-------------------------------------------------\n");
}

int main() {
    // Create two planets
    Planet planet1 = {5.972e24, 0.0, 0.0, 0.0, 0.0}; // Earth-like
    Planet planet2 = {7.348e22, 384400000.0, 0.0, 0.0, 1022.0}; // Moon-like

    // Main simulation loop
    for (int step = 0; step < NUM_STEPS; step++) {
        double fx, fy;
        
        // Calculate the gravitational force exerted on each planet
        calculateGravitationalForce(&planet1, &planet2, &fx, &fy);
        updatePlanet(&planet1, fx, fy);
        
        calculateGravitationalForce(&planet2, &planet1, &fx, &fy);
        updatePlanet(&planet2, -fx, -fy); // Apply force in the opposite direction
        
        // Print the current state of the planets
        printPlanetsState(&planet1, &planet2, step);
        
        // Slow down the output for better readability
        // In a real application, we could use sleep or wait for a user input
    }

    return 0;
}