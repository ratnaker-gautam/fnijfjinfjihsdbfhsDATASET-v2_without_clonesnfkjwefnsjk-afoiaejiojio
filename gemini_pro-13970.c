//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define EPSILON 1e-6 // Tolerance for collision detection (m)
#define DT 1e-5 // Time step (s)

typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

Planet* create_planet(double mass, double x, double y, double vx, double vy) {
    Planet* planet = (Planet*) malloc(sizeof(Planet));
    planet->mass = mass;
    planet->x = x;
    planet->y = y;
    planet->vx = vx;
    planet->vy = vy;
    return planet;
}

void free_planet(Planet* planet) {
    free(planet);
}

void update_positions(Planet* planets, int n) {
    for (int i = 0; i < n; i++) {
        Planet* planet_i = &planets[i];
        
        // Calculate acceleration
        double ax = 0, ay = 0;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            Planet* planet_j = &planets[j];
            
            double dx = planet_j->x - planet_i->x;
            double dy = planet_j->y - planet_i->y;
            double r = sqrt(dx * dx + dy * dy);
            
            ax += G * planet_j->mass * dx / (r * r * r);
            ay += G * planet_j->mass * dy / (r * r * r);
        }
        
        // Update velocity
        planet_i->vx += ax * DT;
        planet_i->vy += ay * DT;
        
        // Update position
        planet_i->x += planet_i->vx * DT;
        planet_i->y += planet_i->vy * DT;
    }
}

void detect_collisions(Planet* planets, int n) {
    for (int i = 0; i < n; i++) {
        Planet* planet_i = &planets[i];
        
        // Check for collisions with other planets
        for (int j = i + 1; j < n; j++) {
            Planet* planet_j = &planets[j];
            
            double dx = planet_j->x - planet_i->x;
            double dy = planet_j->y - planet_i->y;
            double r = sqrt(dx * dx + dy * dy);
            
            // If the planets are colliding, merge them
            if (r < EPSILON) {
                planet_i->mass += planet_j->mass;
                planet_i->vx = (planet_i->vx * planet_i->mass + planet_j->vx * planet_j->mass) / (planet_i->mass + planet_j->mass);
                planet_i->vy = (planet_i->vy * planet_i->mass + planet_j->vy * planet_j->mass) / (planet_i->mass + planet_j->mass);
                
                // Remove the merged planet
                free_planet(planet_j);
                for (int k = j + 1; k < n; k++) {
                    planets[k - 1] = planets[k];
                }
                n--;
                j--;
            }
        }
    }
}

int main() {
    // Create the planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5e22, 1e11, 0, 0, 30000}, // Mercury
        {1e23, 1.5e11, 0, 0, 24000}, // Venus
        {6e23, 2e11, 0, 0, 21000}, // Earth
        {1.9e23, 2.5e11, 0, 0, 18000}, // Mars
        {1.9e23, 7.5e11, 0, 0, 13000}, // Jupiter
        {5.7e23, 1.4e12, 0, 0, 9000}, // Saturn
        {8.7e23, 2.8e12, 0, 0, 6000}, // Uranus
        {1e24, 4.5e12, 0, 0, 5000}, // Neptune
        {1e23, 5.9e12, 0, 0, 4000}, // Pluto
    };
    int n = sizeof(planets) / sizeof(planets[0]);
    
    // Simulate the planets
    for (int i = 0; i < 10000; i++) {
        update_positions(planets, n);
        detect_collisions(planets, n);
    }
    
    // Print the final positions of the planets
    for (int i = 0; i < n; i++) {
        Planet* planet = &planets[i];
        printf("%f %f\n", planet->x, planet->y);
    }
    
    // Free the planets
    for (int i = 0; i < n; i++) {
        free_planet(&planets[i]);
    }
    
    return 0;
}