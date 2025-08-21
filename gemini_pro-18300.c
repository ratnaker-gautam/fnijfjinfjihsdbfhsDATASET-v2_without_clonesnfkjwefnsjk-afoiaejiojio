//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.674e-11  // Gravitational constant in m^3 kg^-1 s^-2
#define dt 1         // Time step in seconds

typedef struct {
    double mass;     // Mass in kg
    double x;        // X-coordinate in m
    double y;        // Y-coordinate in m
    double vx;       // X-velocity in m/s
    double vy;       // Y-velocity in m/s
} Planet;

// Updates the velocity and position of a planet based on the gravitational forces from other planets
void updatePlanet(Planet *planet, const Planet *planets, int numPlanets) {
    double fx = 0, fy = 0;  // Initialize force components to zero
    
    for (int i = 0; i < numPlanets; i++) {
        if (planet == &planets[i]) continue;  // Skip self-gravity
        
        // Calculate the force between the two planets
        double dx = planets[i].x - planet->x;
        double dy = planets[i].y - planet->y;
        double r = sqrt(dx * dx + dy * dy);  // Distance between planets
        double force = G * planet->mass * planets[i].mass / (r * r);
        
        // Accumulate the force components
        fx += force * dx / r;
        fy += force * dy / r;
    }
    
    // Update the velocity and position
    planet->vx += fx * dt / planet->mass;
    planet->vy += fy * dt / planet->mass;
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
}

int main() {
    // Create an array of planets
    Planet planets[] = {
        // Mass (kg), X-position (m), Y-position (m), X-velocity (m/s), Y-velocity (m/s)
        {1e24, 0, 0, 0, 0},  // Sun
        {5.972e24, 1e11, 0, 0, 30000},  // Earth
        {7.349e22, 2e11, 0, 0, 24000},  // Moon
        {1.899e27, 3e11, 0, 0, 15000},  // Jupiter
    };
    
    int numPlanets = sizeof(planets) / sizeof(planets[0]);  // Number of planets
    
    // Run the simulation for a certain number of time steps
    int numSteps = 10000;
    for (int i = 0; i < numSteps; i++) {
        // Update the velocity and position of each planet
        for (int j = 0; j < numPlanets; j++) {
            updatePlanet(&planets[j], planets, numPlanets);
        }
        
        // Print the positions of the planets
        for (int j = 0; j < numPlanets; j++) {
            printf("%d: (%lf, %lf)\n", j, planets[j].x, planets[j].y);
        }
        printf("\n");
    }
    return 0;
}