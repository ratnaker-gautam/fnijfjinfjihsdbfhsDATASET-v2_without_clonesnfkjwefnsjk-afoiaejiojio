//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: mathematical
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational Constant (m^3 kg^−1 s^−2)
#define NUM_PLANETS 3
#define TIME_STEP 3600 // Time step in seconds (1 hour)

// Structure to represent a planet
typedef struct {
    char name[20];
    double mass;      // Mass in kilograms
    double pos[3];    // Position (x, y, z) in meters
    double vel[3];    // Velocity (vx, vy, vz) in meters/second
} Planet;

// Function to calculate gravitational force between two planets
void calculate_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double r[3];
    double distance, distance_cubed;

    for (int i = 0; i < 3; i++) {
        r[i] = p2->pos[i] - p1->pos[i];
    }

    distance = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    distance_cubed = distance * distance * distance;

    // Calculate force (F = G * m1 * m2 / r^2)
    for (int i = 0; i < 3; i++) {
        force[i] = G * (p1->mass * p2->mass / distance_cubed) * r[i];
    }
}

// Function to update velocity and position of a planet using the gravitational force
void update_planet(Planet *planet, double forces[NUM_PLANETS][3]) {
    double acceleration[3] = {0.0, 0.0, 0.0};

    // Calculate total acceleration from all forces
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (planet != &planet[i]) {
            for (int j = 0; j < 3; j++) {
                acceleration[j] += forces[i][j] / planet->mass;
            }
        }
    }

    // Update velocity and position using the acceleration
    for (int i = 0; i < 3; i++) {
        planet->vel[i] += acceleration[i] * TIME_STEP;
        planet->pos[i] += planet->vel[i] * TIME_STEP;
    }
}

// Function to print the state of the planets
void print_planets(Planet planets[NUM_PLANETS]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s, Position: (%lf, %lf, %lf), Velocity: (%lf, %lf, %lf)\n",
               planets[i].name,
               planets[i].pos[0], planets[i].pos[1], planets[i].pos[2],
               planets[i].vel[0], planets[i].vel[1], planets[i].vel[2]);
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"PlanetA", 5.972e24, {1.496e11, 0.0, 0.0}, {0.0, 29780.0, 0.0}},
        {"PlanetB", 6.4171e23, {2.279e11, 0.0, 0.0}, {0.0, 24077.0, 0.0}},
        {"PlanetC", 1.989e30, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}}
    };

    for (int t = 0; t < 24; t++) { // Simulate for 24 hours
        double forces[NUM_PLANETS][3] = {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}};

        // Calculate gravitational forces
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double force[3];
                    calculate_gravitational_force(&planets[i], &planets[j], force);
                    for (int k = 0; k < 3; k++) {
                        forces[i][k] += force[k]; // Accumulate forces
                    }
                }
            }
        }

        // Update the planets' velocities and positions
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet(&planets[i], forces);
        }

        printf("After %d hours:\n", (t + 1));
        print_planets(planets);
        printf("\n");
    }

    return 0;
}