//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define G 6.67430e-11   // gravitational constant
#define TIMESTEP 3600   // 1 hour in seconds
#define ORBITAL_RADIUS_FACTOR 1.5e11

typedef struct {
    char name[20];
    double mass;         // in kg
    double position[3];  // x, y, z coordinates
    double velocity[3];  // dx/dt, dy/dt, dz/dt
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize planets with their mass, positions, and velocities
    sprintf(planets[0].name, "Mercury");
    planets[0].mass = 3.3011e23;
    planets[0].position[0] = 0.387 * ORBITAL_RADIUS_FACTOR;
    planets[0].position[1] = 0;
    planets[0].position[2] = 0;
    planets[0].velocity[0] = 0;
    planets[0].velocity[1] = 47.87e3;
    planets[0].velocity[2] = 0;

    sprintf(planets[1].name, "Venus");
    planets[1].mass = 4.8675e24;
    planets[1].position[0] = 0.723 * ORBITAL_RADIUS_FACTOR;
    planets[1].position[1] = 0;
    planets[1].position[2] = 0;
    planets[1].velocity[0] = 0;
    planets[1].velocity[1] = 35.02e3;
    planets[1].velocity[2] = 0;

    sprintf(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].position[0] = 1.000 * ORBITAL_RADIUS_FACTOR;
    planets[2].position[1] = 0;
    planets[2].position[2] = 0;
    planets[2].velocity[0] = 0;
    planets[2].velocity[1] = 29.78e3;
    planets[2].velocity[2] = 0;

    sprintf(planets[3].name, "Mars");
    planets[3].mass = 6.4171e23;
    planets[3].position[0] = 1.524 * ORBITAL_RADIUS_FACTOR;
    planets[3].position[1] = 0;
    planets[3].position[2] = 0;
    planets[3].velocity[0] = 0;
    planets[3].velocity[1] = 24.077e3;
    planets[3].velocity[2] = 0;

    sprintf(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].position[0] = 5.204 * ORBITAL_RADIUS_FACTOR;
    planets[4].position[1] = 0;
    planets[4].position[2] = 0;
    planets[4].velocity[0] = 0;
    planets[4].velocity[1] = 13.07e3;
    planets[4].velocity[2] = 0;

    sprintf(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].position[0] = 9.582 * ORBITAL_RADIUS_FACTOR;
    planets[5].position[1] = 0;
    planets[5].position[2] = 0;
    planets[5].velocity[0] = 0;
    planets[5].velocity[1] = 9.69e3;
    planets[5].velocity[2] = 0;

    sprintf(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].position[0] = 19.218 * ORBITAL_RADIUS_FACTOR;
    planets[6].position[1] = 0;
    planets[6].position[2] = 0;
    planets[6].velocity[0] = 0;
    planets[6].velocity[1] = 6.81e3;
    planets[6].velocity[2] = 0;

    sprintf(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].position[0] = 30.067 * ORBITAL_RADIUS_FACTOR;
    planets[7].position[1] = 0;
    planets[7].position[2] = 0;
    planets[7].velocity[0] = 0;
    planets[7].velocity[1] = 5.43e3;
    planets[7].velocity[2] = 0;
}

void print_planet_stats(const Planet *planet, int time_elapsed) {
    printf("Time Elapsed: %d hours\n", time_elapsed / 3600);
    printf("Planet: %s\n", planet->name);
    printf("Position: (%.2e, %.2e, %.2e) m\n", planet->position[0], planet->position[1], planet->position[2]);
    printf("Velocity: (%.2e, %.2e, %.2e) m/s\n\n", planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

void update_planets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Basic gravitational simulation, not considering other planets interactions yet
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx*dx + dy*dy + dz*dz);

                // Gravitational force calculation (F = G * m1 * m2 / r^2)
                double force = G * (planets[i].mass * planets[j].mass) / (distance * distance);

                planets[i].velocity[0] += (force * dx / distance / planets[i].mass) * TIMESTEP;
                planets[i].velocity[1] += (force * dy / distance / planets[i].mass) * TIMESTEP;
                planets[i].velocity[2] += (force * dz / distance / planets[i].mass) * TIMESTEP;
            }
        }

        // Update position based on velocity
        planets[i].position[0] += planets[i].velocity[0] * TIMESTEP;
        planets[i].position[1] += planets[i].velocity[1] * TIMESTEP;
        planets[i].position[2] += planets[i].velocity[2] * TIMESTEP;
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    int total_time = 24 * 7 * 3600; // simulate 1 week
    for (int t = 0; t <= total_time; t += TIMESTEP) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            print_planet_stats(&planets[i], t);
        }
        update_planets(planets);
        printf("========================================\n");
    }
    return 0;
}