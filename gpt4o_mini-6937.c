//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant

// Structure to represent a planet
typedef struct {
    double mass; // Mass of the planet (kg)
    double x, y; // Position (m)
    double vx, vy; // Velocity (m/s)
} Planet;

// Function to calculate gravitational force between two planets
void calculate_gravitational_force(Planet *p1, Planet *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Prevent division by zero
    
    double force = G * (p1->mass * p2->mass) / (distance * distance);
    
    *fx = force * (dx / distance); // x-component of force
    *fy = force * (dy / distance); // y-component of force
}

// Function to update the planet's position and velocity
void update_planet(Planet *p, double fx, double fy, double dt) {
    // Update velocity based on acceleration
    double ax = fx / p->mass;
    double ay = fy / p->mass;
    p->vx += ax * dt;
    p->vy += ay * dt;
    
    // Update position based on velocity
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Function to display the planet information
void display_planet(Planet p) {
    printf("Planet: Mass = %.2e kg, Position = (%.2f, %.2f) m, Velocity = (%.2f, %.2f) m/s\n", 
           p.mass, p.x, p.y, p.vx, p.vy);
}

int main() {
    // Create two planets
    Planet planet1 = {5.972e24, 0.0, 0.0, 0.0, 0.0}; // Earth-like planet
    Planet planet2 = {7.348e22, 384400000.0, 0.0, 0.0, 1022.0}; // Moon-like planet

    double dt = 60.0; // Time step in seconds
    double time = 0.0; // Total simulation time
    double fx, fy; // Force components
    
    printf("Gravity Simulation of Two Planets\n");
    printf("===================================\n");

    // Run the simulation for a certain duration
    for (int i = 0; i < 1000; i++) {
        // Calculate gravitational force between planet1 and planet2
        calculate_gravitational_force(&planet1, &planet2, &fx, &fy);
        
        // Update the planets
        update_planet(&planet1, -fx, -fy, dt); // Force on planet1 is opposite to the force it exerts on planet2
        update_planet(&planet2, fx, fy, dt);

        // Display the status of planets
        printf("Time: %.2fs\n", time);
        display_planet(planet1);
        display_planet(planet2);
        printf("\n");
        
        // Increment time
        time += dt;
    }
    
    return 0;
}