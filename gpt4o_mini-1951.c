//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define NUM_PLANETS 3 // Number of planets in the simulation

typedef struct {
    char name[20];
    double mass; // Mass in kg
    double position[3]; // Position in meters (x, y, z)
    double velocity[3]; // Velocity in m/s (vx, vy, vz)
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with mass, position, and velocity
    // Earth
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24;
    planets[0].position[0] = 1.496e11; // 1 AU in meters
    planets[0].position[1] = 0.0;
    planets[0].position[2] = 0.0;
    planets[0].velocity[0] = 0.0;
    planets[0].velocity[1] = 29780; // Earth's orbital velocity in m/s
    planets[0].velocity[2] = 0.0;

    // Mars
    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 6.4171e23;
    planets[1].position[0] = 2.279e11; // 1.52 AU in meters
    planets[1].position[1] = 0.0;
    planets[1].position[2] = 0.0;
    planets[1].velocity[0] = 0.0;
    planets[1].velocity[1] = 24077; // Mars' orbital velocity in m/s
    planets[1].velocity[2] = 0.0;

    // Jupiter
    snprintf(planets[2].name, sizeof(planets[2].name), "Jupiter");
    planets[2].mass = 1.898e27;
    planets[2].position[0] = 7.785e11; // 5.2 AU in meters
    planets[2].position[1] = 0.0;
    planets[2].position[2] = 0.0;
    planets[2].velocity[0] = 0.0;
    planets[2].velocity[1] = 13070; // Jupiter's orbital velocity in m/s
    planets[2].velocity[2] = 0.0;
}

void compute_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double r[3], distance, f;

    // Calculate the vector from p1 to p2
    for (int i = 0; i < 3; i++) {
        r[i] = p2->position[i] - p1->position[i];
    }

    // Calculate distance using the Euclidean distance formula
    distance = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);

    // Calculate gravitational force
    f = (G * p1->mass * p2->mass) / (distance * distance);

    // Normalize force vector
    for (int i = 0; i < 3; i++) {
        force[i] = f * (r[i] / distance);
    }
}

void update_planet_positions(Planet planets[]) {
    double forces[NUM_PLANETS][3] = {0};

    // Calculate the gravitational forces between each pair of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            double force[3];
            compute_gravitational_force(&planets[i], &planets[j], force);
            for (int k = 0; k < 3; k++) {
                forces[i][k] += force[k]; // Accumulate force on p1
                forces[j][k] -= force[k]; // Accumulate force on p2 (action-reaction)
            }
        }
    }

    // Update positions and velocities using the accumulated forces
    for (int i = 0; i < NUM_PLANETS; i++) {
        double acceleration[3];
        for (int j = 0; j < 3; j++) {
            acceleration[j] = forces[i][j] / planets[i].mass; // F = ma -> a = F/m
            planets[i].velocity[j] += acceleration[j] * TIME_STEP; // Update velocity
            planets[i].position[j] += planets[i].velocity[j] * TIME_STEP; // Update position
        }
    }
}

void print_planet_states(Planet planets[]) {
    printf("\nCurrent states of planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position (x=%.2e, y=%.2e, z=%.2e) "
               "Velocity (vx=%.2e, vy=%.2e, vz=%.2e)\n",
               planets[i].name, planets[i].position[0], planets[i].position[1], planets[i].position[2],
               planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    const int steps = 1000; // Number of simulation steps
    for (int i = 0; i < steps; i++) {
        update_planet_positions(planets);
        print_planet_states(planets);
    }

    return 0;
}