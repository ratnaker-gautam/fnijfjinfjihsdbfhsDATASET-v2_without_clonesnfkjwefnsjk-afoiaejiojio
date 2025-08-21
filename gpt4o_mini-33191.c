//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Universal gravitational constant
#define NUM_PLANETS 3
#define TIME_STEP 1.0 // Time step for simulation in seconds

typedef struct {
    double mass;     // Mass of the planet in kg
    double pos[2];   // Position of the planet in meters (x, y)
    double vel[2];   // Velocity of the planet in meters/second (vx, vy)
} Planet;

void initialize_planets(Planet planets[]) {
    // Initializing planets with arbitrary mass, position, and velocity
    planets[0].mass = 5.972e24; // Earth
    planets[0].pos[0] = 0.0; // x position
    planets[0].pos[1] = 0.0; // y position
    planets[0].vel[0] = 0.0; // Velocity x
    planets[0].vel[1] = 0.0; // Velocity y

    planets[1].mass = 7.348e22; // Moon
    planets[1].pos[0] = 384400000; // x position (approx distance to Earth)
    planets[1].pos[1] = 0.0; // y position
    planets[1].vel[0] = 0.0; // Velocity x
    planets[1].vel[1] = 1022; // Velocity y

    planets[2].mass = 1.989e30; // Sun
    planets[2].pos[0] = 149600000000; // x position (approx distance from Sun to Earth)
    planets[2].pos[1] = 0.0; // y position
    planets[2].vel[0] = 0.0; // Velocity x
    planets[2].vel[1] = 29780; // Velocity y
}

void calculate_gravity_force(Planet *p1, Planet *p2, double *force) {
    // Calculate the gravitational force exerted by p2 on p1
    double dx = p2->pos[0] - p1->pos[0];
    double dy = p2->pos[1] - p1->pos[1];
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid division by zero

    double F = (G * p1->mass * p2->mass) / (distance * distance);
    force[0] += F * (dx / distance); // Force components
    force[1] += F * (dy / distance);
}

void update_planet_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].pos[0] += planets[i].vel[0] * TIME_STEP; // Update position
        planets[i].pos[1] += planets[i].vel[1] * TIME_STEP;
    }
}

void update_velocities(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double net_force[2] = {0.0, 0.0}; // Reset net force
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double force[2] = {0.0, 0.0};
                calculate_gravity_force(&planets[i], &planets[j], force);
                net_force[0] += force[0];
                net_force[1] += force[1];
            }
        }
        // Update velocity based on net force
        planets[i].vel[0] += (net_force[0] / planets[i].mass) * TIME_STEP;
        planets[i].vel[1] += (net_force[1] / planets[i].mass) * TIME_STEP;
    }
}

void print_planet_states(const Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position(%.2e, %.2e) Velocity(%.2e, %.2e) Mass(%.2e)\n",
                i, planets[i].pos[0], planets[i].pos[1],
                planets[i].vel[0], planets[i].vel[1], planets[i].mass);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        print_planet_states(planets);
        update_velocities(planets);
        update_planet_positions(planets);
        usleep(1000000); // Sleep for a second to simulate time
    }

    return 0;
}