//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define DT 0.01 // Time step for simulations
#define NUM_PLANETS 3 // Number of planets to simulate

typedef struct {
    double x, y, z; // Position in 3D space
    double mass; // Mass of the planet
    double vx, vy, vz; // Velocity components
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize the positions, masses, and velocities of the planets
    planets[0] = (Planet){0, 0, 0, 1.989e30, 0, 0, 0}; // Sun
    planets[1] = (Planet){1.496e11, 0, 0, 5.972e24, 0, 29780, 0}; // Earth
    planets[2] = (Planet){2.279e11, 0, 0, 6.417e23, 0, 24070, 0}; // Mars
}

double calculate_distance(Planet p1, Planet p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2) + pow(p1.z - p2.z, 2));
}

void update_velocities(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double distance = calculate_distance(planets[i], planets[j]);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                double fx = force * (planets[j].x - planets[i].x) / distance;
                double fy = force * (planets[j].y - planets[i].y) / distance;
                double fz = force * (planets[j].z - planets[i].z) / distance;
                
                planets[i].vx += fx / planets[i].mass * DT;
                planets[i].vy += fy / planets[i].mass * DT;
                planets[i].vz += fz / planets[i].mass * DT;
            }
        }
    }
}

void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

void print_positions(Planet *planets, int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position (%.2e, %.2e, %.2e)\n", 
               i, planets[i].x, planets[i].y, planets[i].z);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    int simulation_steps = 1000; // Number of steps to simulate

    for (int step = 0; step < simulation_steps; step++) {
        update_velocities(planets);
        update_positions(planets);
        print_positions(planets, step);
    }

    return 0;
}