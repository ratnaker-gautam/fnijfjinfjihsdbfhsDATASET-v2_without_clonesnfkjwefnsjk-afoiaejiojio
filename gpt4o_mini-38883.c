//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define NUM_PLANETS 5  // Number of planets
#define TIME_STEP 0.01 // Time step for simulation
#define MAX_TIME 10.0  // Maximum time for simulation

typedef struct {
    double mass;     // Mass of the planet
    double pos[2];   // Position (x, y)
    double vel[2];   // Velocity (vx, vy)
} Planet;

void init_planets(Planet planets[]) {
    planets[0] = (Planet){5.972e24, {0.0, 0.0}, {0.0, 0.0}}; // Earth
    planets[1] = (Planet){6.39e23, {2.0e11, 0.0}, {0.0, 24000.0}}; // Mars
    planets[2] = (Planet){7.34767309e22, {3.84e8, 0.0}, {0.0, 1022.0}}; // Moon
    planets[3] = (Planet){1.898e27, {7.78e11, 0.0}, {0.0, 13000.0}}; // Jupiter
    planets[4] = (Planet){6.42e23, {1.0e11, -1.5e11}, {3000.0, 0.0}}; // A random planet
}

void calculate_forces(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = 0.0;  // Reset forces
        forces[i][1] = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].pos[0] - planets[i].pos[0];
                double dy = planets[j].pos[1] - planets[i].pos[1];
                double r = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (r * r);
                forces[i][0] += (force * dx / r); // Force in x-direction
                forces[i][1] += (force * dy / r); // Force in y-direction
            }
        }
    }
}

void update_planets(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocity
        planets[i].vel[0] += (forces[i][0] / planets[i].mass) * TIME_STEP;
        planets[i].vel[1] += (forces[i][1] / planets[i].mass) * TIME_STEP;

        // Update position
        planets[i].pos[0] += planets[i].vel[0] * TIME_STEP;
        planets[i].pos[1] += planets[i].vel[1] * TIME_STEP;
    }
}

void print_planet_positions(Planet planets[], double time) {
    printf("Time: %.2f\n", time);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d | Position: (%.2e, %.2e) | Mass: %.2e kg\n", 
            i, planets[i].pos[0], planets[i].pos[1], planets[i].mass);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS][2]; // Forces on each planet

    init_planets(planets);

    for (double t = 0; t <= MAX_TIME; t += TIME_STEP) {
        calculate_forces(planets, forces);
        update_planets(planets, forces);
        print_planet_positions(planets, t);
        usleep(500000); // Sleep for half a second for better visibility
    }

    return 0;
}