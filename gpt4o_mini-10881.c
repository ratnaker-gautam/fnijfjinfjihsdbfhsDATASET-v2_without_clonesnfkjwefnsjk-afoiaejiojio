//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265
#define NUM_PLANETS 5
#define SIMULATION_STEPS 1000
#define TIME_DELTA 0.01 // Time step in seconds

typedef struct {
    char name[20];
    double mass;        // In kilograms
    double pos[2];      // Position (x, y)
    double vel[2];      // Velocity (vx, vy)
    double radius;      // Radius for display (optional)
} Planet;

Planet planets[NUM_PLANETS];

void initialize_planets() {
    // Initialize planets with arbitrary positions, masses, and velocities
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24; // kg
    planets[0].pos[0] = 0; // x position
    planets[0].pos[1] = 0; // y position
    planets[0].vel[0] = 0; // x velocity
    planets[0].vel[1] = 0; // y velocity
    planets[0].radius = 6.371e6; // radius in meters

    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 6.4171e23; // kg
    planets[1].pos[0] = 2.279e11; // approximate distance from the sun in meters
    planets[1].pos[1] = 0; // y position
    planets[1].vel[0] = 0; // x velocity
    planets[1].vel[1] = 24000; // y velocity calculated as some fraction of its orbit
    planets[1].radius = 3.3895e6; // radius in meters

    // Add more planets as needed, or use a loop for generalization
    // Let's just add three more with arbitrary values for the sake of the example
    snprintf(planets[2].name, sizeof(planets[2].name), "Venus");
    planets[2].mass = 4.8675e24;
    planets[2].pos[0] = 1.082e11;
    planets[2].pos[1] = 0;
    planets[2].vel[0] = 0;
    planets[2].vel[1] = 35000;
    planets[2].radius = 6.0518e6;

    snprintf(planets[3].name, sizeof(planets[3].name), "Jupiter");
    planets[3].mass = 1.898e27;
    planets[3].pos[0] = 7.785e11;
    planets[3].pos[1] = 0;
    planets[3].vel[0] = 0;
    planets[3].vel[1] = 13000;
    planets[3].radius = 6.9911e7;

    snprintf(planets[4].name, sizeof(planets[4].name), "Saturn");
    planets[4].mass = 5.6834e26;
    planets[4].pos[0] = 1.429e12;
    planets[4].pos[1] = 0;
    planets[4].vel[0] = 0;
    planets[4].vel[1] = 9000;
    planets[4].radius = 5.8232e7;
}

void simulate_step() {
    // Calculate gravitational forces and update positions and velocities
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                // Calculate distance between planets
                double dx = planets[j].pos[0] - planets[i].pos[0];
                double dy = planets[j].pos[1] - planets[i].pos[1];
                double distance = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                
                // Calculate acceleration
                double ax = (force / planets[i].mass) * (dx / distance);
                double ay = (force / planets[i].mass) * (dy / distance);
                
                // Update velocities and positions
                planets[i].vel[0] += ax * TIME_DELTA;
                planets[i].vel[1] += ay * TIME_DELTA;
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].pos[0] += planets[i].vel[0] * TIME_DELTA;
        planets[i].pos[1] += planets[i].vel[1] * TIME_DELTA;
    }
}

void print_planets() {
    printf("\nPlanetary System Simulation:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position(%.2e, %.2e), Velocity(%.2e, %.2e)\n",
               planets[i].name, planets[i].pos[0], planets[i].pos[1],
               planets[i].vel[0], planets[i].vel[1]);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_planets();

    // Simulation loop
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        simulate_step();
        print_planets();
        printf("\n================== Step %d ==================\n", step + 1);
    }

    return 0;
}