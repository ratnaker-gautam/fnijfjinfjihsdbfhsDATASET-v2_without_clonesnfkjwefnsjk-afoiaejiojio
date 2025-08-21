//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 1000
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // Position in space
    double y;    // Position in space
    double vx;   // Velocity in x
    double vy;   // Velocity in y
} Planet;

// Function to calculate the gravitational force
void calculate_gravitational_force(Planet *p1, Planet *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    
    *fx += (force * dx) / distance; // Force in x direction
    *fy += (force * dy) / distance; // Force in y direction
}

// Function to update planet position and velocity
void update_planet(Planet *planet, double fx, double fy, double time_step) {
    // Update velocities based on forces
    planet->vx += (fx / planet->mass) * time_step;
    planet->vy += (fy / planet->mass) * time_step;

    // Update positions based on velocities
    planet->x += planet->vx * time_step;
    planet->y += planet->vy * time_step;
}

// Function to initialize planets
void initialize_planets(Planet planets[]) {
    // Planet names and properties
    const char *names[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    const double masses[] = {3.285e23, 4.867e24, 5.972e24, 6.417e23, 1.898e27, 5.683e26, 8.681e25, 1.024e26};
    const double initial_positions[][2] = {
        {57.91e9, 0}, {108.21e9, 0}, {149.60e9, 0}, {227.93e9, 0},
        {778.57e9, 0}, {1433.53e9, 0}, {2872.46e9, 0}, {4495.06e9, 0}
    };
    const double initial_velocities[][2] = {
        {0, 47.87e3}, {0, 35.02e3}, {0, 29.78e3}, {0, 24.07e3},
        {0, 13.07e3}, {0, 9.69e3}, {0, 6.81e3}, {0, 5.43e3}
    };

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].mass = masses[i];
        planets[i].x = initial_positions[i][0];
        planets[i].y = initial_positions[i][1];
        planets[i].vx = initial_velocities[i][0];
        planets[i].vy = initial_velocities[i][1];
    }
}

// Main function to simulate the solar system
int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    double time_step = 60 * 60; // 1 hour in seconds

    // Open a file to record the simulation data
    FILE *file = fopen("solar_system_simulation.csv", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing\n");
        return EXIT_FAILURE;
    }

    // Write header to CSV
    fprintf(file, "Time (hours), Planet, X (m), Y (m), Velocity X (m/s), Velocity Y (m/s)\n");

    // Simulate motion over time
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        double time = step * time_step / 3600.0; // in hours

        // Record the state of each planet
        for (int i = 0; i < NUM_PLANETS; i++) {
            fprintf(file, "%.2f, %s, %.2e, %.2e, %.2e, %.2e\n",
                    time, planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
        }

        // Calculate new positions based on gravitational forces
        for (int i = 0; i < NUM_PLANETS; i++) {
            double fx = 0.0, fy = 0.0;
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    calculate_gravitational_force(&planets[i], &planets[j], &fx, &fy);
                }
            }
            update_planet(&planets[i], fx, fy, time_step);
        }
    }

    fclose(file);
    printf("Simulation completed. Results saved to solar_system_simulation.csv\n");
    return EXIT_SUCCESS;
}