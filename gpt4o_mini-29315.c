//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define NUM_PLANETS 5 // Number of planets in the simulation
#define SIMULATION_TIME 10 // Total time to simulate (in seconds)
#define TIME_STEP 0.1 // Time step for the simulation (in seconds)

typedef struct {
    double mass; // Mass of the planet (in kg)
    double x;    // X position (in meters)
    double y;    // Y position (in meters)
    double vx;   // Velocity in x direction (in m/s)
    double vy;   // Velocity in y direction (in m/s)
} Planet;

void initialize_planets(Planet planets[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 1000 + 1) * 1e24; // Random mass between 1e24 and 1e27 kg
        planets[i].x = (rand() % 200 - 100) * 1e9; // Random x position between -100 billion and 100 billion meters
        planets[i].y = (rand() % 200 - 100) * 1e9; // Random y position between -100 billion and 100 billion meters
        planets[i].vx = (rand() % 200 - 100) * 1e3; // Random velocity between -100 km/s and 100 km/s
        planets[i].vy = (rand() % 200 - 100) * 1e3; // Random velocity between -100 km/s and 100 km/s
    }
}

void compute_gravity(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = 0.0; // Reset force in x direction
        forces[i][1] = 0.0; // Reset force in y direction
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                forces[i][0] += force * (dx / distance); // Fx
                forces[i][1] += force * (dy / distance); // Fy
            }
        }
    }
}

void update_positions(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // F = m * a => a = F / m
        double ax = forces[i][0] / planets[i].mass; // Acceleration in x
        double ay = forces[i][1] / planets[i].mass; // Acceleration in y

        // Update velocities
        planets[i].vx += ax * TIME_STEP;
        planets[i].vy += ay * TIME_STEP;

        // Update positions
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void display_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Mass = %.2e kg, Position = (%.2e m, %.2e m), Velocity = (%.2e m/s, %.2e m/s)\n",
               i + 1, planets[i].mass, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS][2]; // Store forces acting on each planet
    initialize_planets(planets);

    for (double t = 0; t <= SIMULATION_TIME; t += TIME_STEP) {
        printf("\nTime = %.2f s\n", t);
        compute_gravity(planets, forces);
        update_positions(planets, forces);
        display_planets(planets);
    }

    return 0;
}