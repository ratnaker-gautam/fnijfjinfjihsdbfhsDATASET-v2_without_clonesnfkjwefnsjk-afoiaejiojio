//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1   // Time step in seconds
#define NUM_PLANETS 3 // Number of planets

typedef struct {
    double mass;  // Mass of the planet
    double x;     // X position
    double y;     // Y position
    double vx;    // X velocity
    double vy;    // Y velocity
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_gravity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Avoid division by zero
    if (distance == 0) return;

    double force = (G * p1->mass * p2->mass) / (distance * distance);
    double fx = force * (dx / distance); // Force in x direction
    double fy = force * (dy / distance); // Force in y direction

    p1->vx += fx / p1->mass * TIME_STEP; // Update velocity
    p1->vy += fy / p1->mass * TIME_STEP; // Update velocity
}

// Function to update the position of the planets based on their velocity
void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP; // Update x position
        planets[i].y += planets[i].vy * TIME_STEP; // Update y position
    }
}

// Function to print the state of the planets
void print_planets(const Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d -> Mass: %.2e kg | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
                i + 1, planets[i].mass, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("\n");
}

int main() {
    // Initialize planets
    Planet planets[NUM_PLANETS] = {
        {5.972e24, 0.0, 0.0, 0.0, 0.0},     // Earth-like planet
        {7.348e22, 384400000.0, 0.0, 0.0, 1022.0}, // Moon-like satellite
        {1.989e30, 1.496e11, 0.0, 0.0, 0.0}  // Sun-like star
    };

    // Simulation loop
    for (int t = 0; t < 100; t++) { // Simulate for 100 time steps
        printf("Time: %d sec\n", t);
        
        // Calculate gravitational forces
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    calculate_gravity(&planets[i], &planets[j]);
                }
            }
        }

        // Update positions
        update_positions(planets);

        // Print the current state of the planets
        print_planets(planets);
        
        // Sleep for visibility during simulation
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}