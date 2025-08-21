//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define EPS 1e-6     // Tolerance for collision detection

// Planet structure
typedef struct {
    double mass;     // Mass in kilograms
    double x;        // X-coordinate in meters
    double y;        // Y-coordinate in meters
    double vx;       // X-velocity in meters per second
    double vy;       // Y-velocity in meters per second
} Planet;

// Function to calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r2 = dx * dx + dy * dy; // Squared distance between planets
    double force = G * p1->mass * p2->mass / r2;
    double angle = atan2(dy, dx); // Angle of force
    
    // Update forces
    p1->vx += force * cos(angle) / p1->mass;
    p1->vy += force * sin(angle) / p1->mass;
    p2->vx -= force * cos(angle) / p2->mass;
    p2->vy -= force * sin(angle) / p2->mass;
}

// Function to update the positions and velocities of the planets
void updatePlanets(Planet *planets, int numPlanets, double dt) {
    // Calculate forces between all pairs of planets
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            calculateForce(&planets[i], &planets[j]);
        }
    }
    
    // Update positions and velocities
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Function to check for collisions between planets
int checkCollisions(Planet *planets, int numPlanets) {
    // Iterate through all pairs of planets
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double r2 = dx * dx + dy * dy; // Squared distance between planets
            
            // Check if the planets are colliding
            if (r2 < EPS) {
                return 1;
            }
        }
    }
    
    // No collisions detected
    return 0;
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {6e24, 1e11, 0, 0, 30e3}, // Jupiter
        {5e24, -1e11, 0, 0, -20e3}, // Saturn
        {1e24, 2e11, 0, 0, 10e3}, // Uranus
        {9e23, -2e11, 0, 0, -8e3}, // Neptune
    };
    int numPlanets = sizeof(planets) / sizeof(Planet);
    
    // Set the initial time step
    double dt = 1e6; // 1 million seconds (about 11.5 days)
    
    // Run the simulation
    while (!checkCollisions(planets, numPlanets)) {
        updatePlanets(planets, numPlanets, dt);
        
        // Print the positions and velocities of the planets
        printf("Time: %.2f\n", dt / 86400.0); // Convert time from seconds to days
        for (int i = 0; i < numPlanets; i++) {
            printf("Planet %d: (%.2f, %.2f) km/s\n",
                   i, planets[i].x / 1e9, planets[i].y / 1e9);
        }
        printf("\n");
        
        // Increase the time step
        dt *= 1.1;
    }
    
    // Print a message indicating that a collision has occurred
    printf("Collision detected!\n");
    
    return 0;
}