//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant in m^3 kg^-1 s^-2
#define TIMESTEP 1.0   // Time step for simulation in seconds

typedef struct {
    double mass;      // Mass of the planet in kg
    double position[2]; // Position (x, y) of the planet in meters
    double velocity[2]; // Velocity (vx, vy) of the planet in m/s
} Planet;

void calculate_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    // Avoid division by zero
    if (distance == 0) return;

    double F = G * (p1->mass * p2->mass) / (distance * distance);
    force[0] = F * (dx / distance); // Force in x direction
    force[1] = F * (dy / distance); // Force in y direction
}

void update_planet(Planet *planet, double force[2]) {
    // Update velocity based on force and mass
    planet->velocity[0] += (force[0] / planet->mass) * TIMESTEP;
    planet->velocity[1] += (force[1] / planet->mass) * TIMESTEP;

    // Update position based on velocity
    planet->position[0] += planet->velocity[0] * TIMESTEP;
    planet->position[1] += planet->velocity[1] * TIMESTEP;
}

void print_planet_state(int step, Planet *planet) {
    printf("Step %d: Planet at (%.2f, %.2f) with mass %.2f kg\n", 
           step, planet->position[0], planet->position[1], planet->mass);
}

int main() {
    Planet earth = {5.972e24, {0, 0}, {0, 0}};   // Earth at origin with no initial velocity
    Planet moon = {7.348e22, {384400000, 0}, {0, 1022}}; // Moon at 384400 km from Earth

    const int num_steps = 100;
    
    printf("Starting Gravity Simulation.\n");
    
    for (int step = 0; step < num_steps; step++) {
        double force[2] = {0, 0};

        // Calculate gravitational force
        calculate_gravitational_force(&earth, &moon, force);
        
        // Update positions and velocities of both planets
        update_planet(&earth, force);
        update_planet(&moon, (double[]){-force[0], -force[1]}); // Force acts in opposite direction on moon

        // Print the state of the earth and moon
        print_planet_state(step, &earth);
        print_planet_state(step, &moon);
    }

    printf("Gravity Simulation completed.\n");
    return 0;
}