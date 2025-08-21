//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant
#define PI 3.14159265358979323846
#define NUM_PLANETS 5
#define TIME_STEP 3600  // 1 hour in seconds
#define SIMULATION_TIME (24 * 60 * 60)  // 24 hours

typedef struct {
    char name[30];
    double mass;        // in kg
    double pos[3];      // Position in x, y, z
    double vel[3];      // Velocity in x, y, z
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with masses, positions, and velocities
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24; // kg
    planets[0].pos[0] = 1.496e11; // 1 AU in meters
    planets[0].pos[1] = 0;
    planets[0].pos[2] = 0;
    planets[0].vel[0] = 0;        // stationary for simplicity in y-axis
    planets[0].vel[1] = 29780;    // Earth's orbital velocity in m/s
    planets[0].vel[2] = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 0.64171e24; // Mars mass in kg
    planets[1].pos[0] = 2.279e11; // 1.524 AU in meters
    planets[1].pos[1] = 0;
    planets[1].pos[2] = 0;
    planets[1].vel[0] = 0;
    planets[1].vel[1] = 24077; // Mars orbital velocity in m/s
    planets[1].vel[2] = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Jupiter");
    planets[2].mass = 1.898e27; // Jupiter mass in kg
    planets[2].pos[0] = 7.785e11; // 5.2 AU in meters
    planets[2].pos[1] = 0;
    planets[2].pos[2] = 0;
    planets[2].vel[0] = 0;
    planets[2].vel[1] = 13070; // Jupiter's velocity in m/s
    planets[2].vel[2] = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Saturn");
    planets[3].mass = 5.683e26; // Saturn mass in kg
    planets[3].pos[0] = 1.429e12; // 9.58 AU in meters
    planets[3].pos[1] = 0;
    planets[3].pos[2] = 0;
    planets[3].vel[0] = 0;
    planets[3].vel[1] = 9690; // Saturn's velocity in m/s
    planets[3].vel[2] = 0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Venus");
    planets[4].mass = 4.867e24; // Venus mass in kg
    planets[4].pos[0] = 1.082e11; // 0.72 AU in meters
    planets[4].pos[1] = 0;
    planets[4].pos[2] = 0;
    planets[4].vel[0] = 0;
    planets[4].vel[1] = 35020; // Venus's velocity in m/s
    planets[4].vel[2] = 0;
}

void update_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double r[3];
                double distance = 0;

                for (int k = 0; k < 3; k++) {
                    r[k] = planets[j].pos[k] - planets[i].pos[k];
                }
                distance = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]) + 1e-10; // Avoid division by zero

                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);

                for (int k = 0; k < 3; k++) {
                    double acceleration = (force / planets[i].mass) * (r[k] / distance);
                    planets[i].vel[k] += acceleration * TIME_STEP;
                }
            }
        }

        // Update the positions after calculating all velocities
        for (int k = 0; k < 3; k++) {
            planets[i].pos[k] += planets[i].vel[k] * TIME_STEP;
        }
    }
}

void print_planets(const Planet planets[], int time_step) {
    printf("Time: %d hours\n", time_step / 3600);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s | Position (X, Y, Z): (%.2e, %.2e, %.2e) | Velocity (X, Y, Z): (%.2f, %.2f, %.2f)\n",
               planets[i].name, planets[i].pos[0], planets[i].pos[1], planets[i].pos[2],
               planets[i].vel[0], planets[i].vel[1], planets[i].vel[2]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        print_planets(planets, t);
        update_positions(planets);
    }

    return 0;
}