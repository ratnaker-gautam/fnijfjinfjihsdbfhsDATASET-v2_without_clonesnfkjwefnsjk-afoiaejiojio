//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 3600 // Time step in seconds (1 hour)
#define NUM_PLANETS 3  // Total number of planets

typedef struct {
    double mass;       // Mass of the planet (kg)
    double position[3]; // Position (x, y, z) in meters
    double velocity[3]; // Velocity (vx, vy, vz) in m/s
} Planet;

void calculate_gravitational_force(Planet* p1, Planet* p2, double* force) {
    double r[3], r_mag, r_unit[3];
    for (int i = 0; i < 3; i++) {
        r[i] = p2->position[i] - p1->position[i];
    }

    // Calculate distance magnitude
    r_mag = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    if(r_mag == 0) return; // Avoid division by zero

    // Calculate unit vector
    for (int i = 0; i < 3; i++) {
        r_unit[i] = r[i] / r_mag;
    }

    // Gravitational force magnitude
    double force_mag = (G * p1->mass * p2->mass) / (r_mag * r_mag);

    // Force vector
    for (int i = 0; i < 3; i++) {
        force[i] = force_mag * r_unit[i];
    }
}

void update_planet(Planet* planet, double* net_force) {
    // Calculate acceleration (F = ma => a = F/m)
    double acceleration[3];
    for (int i = 0; i < 3; i++) {
        acceleration[i] = net_force[i] / planet->mass;
    }

    // Update velocity
    for (int i = 0; i < 3; i++) {
        planet->velocity[i] += acceleration[i] * TIME_STEP;
    }

    // Update position
    for (int i = 0; i < 3; i++) {
        planet->position[i] += planet->velocity[i] * TIME_STEP;
    }
}

void print_planet_info(Planet* planet) {
    printf("Mass: %.2e kg, Position: (%.2e, %.2e, %.2e) m, Velocity: (%.2e, %.2e, %.2e) m/s\n",
           planet->mass, planet->position[0], planet->position[1], planet->position[2],
           planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

int main() {
    // Initialize planets
    Planet planets[NUM_PLANETS] = {
        {5.972e24, {0, 0, 0}, {0, 0, 0}},             // Earth
        {7.348e22, {3.844e8, 0, 0}, {0, 1022, 0}},   // Moon
        {1.989e30, {1.496e11, 0, 0}, {0, 29800, 0}} // Sun
    };

    const int simulation_steps = 100; // Total simulation steps

    for (int step = 0; step < simulation_steps; step++) {
        // For each planet, calculate net gravitational force
        for (int i = 0; i < NUM_PLANETS; i++) {
            double net_force[3] = {0, 0, 0};
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double force[3];
                    calculate_gravitational_force(&planets[i], &planets[j], force);
                    for (int k = 0; k < 3; k++) {
                        net_force[k] += force[k];
                    }
                }
            }
            // Update the planet with the net force calculated
            update_planet(&planets[i], net_force);
            print_planet_info(&planets[i]);
        }
        printf("----- Step %d completed -----\n", step + 1);
    }

    return 0;
}