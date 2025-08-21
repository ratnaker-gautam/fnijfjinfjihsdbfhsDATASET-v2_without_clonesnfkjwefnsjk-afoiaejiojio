//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the Earth in kilograms
#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 10

// Define the number of time steps
#define NUM_STEPS 1000

// Define the size of the Solar System in meters
#define SOLAR_SYSTEM_SIZE 1e12

// Define the initial positions and velocities of the Sun and the Earth in meters and meters per second
double sun_x0 = 0;
double sun_y0 = 0;
double sun_vx0 = 0;
double sun_vy0 = 0;
double earth_x0 = 1e11;
double earth_y0 = 0;
double earth_vx0 = 0;
double earth_vy0 = 2e4;

// Define the arrays to store the positions and velocities of the Sun and the Earth
double sun_x[NUM_STEPS];
double sun_y[NUM_STEPS];
double sun_vx[NUM_STEPS];
double sun_vy[NUM_STEPS];
double earth_x[NUM_STEPS];
double earth_y[NUM_STEPS];
double earth_vx[NUM_STEPS];
double earth_vy[NUM_STEPS];

int main() {
    // Initialize the positions and velocities of the Sun and the Earth
    sun_x[0] = sun_x0;
    sun_y[0] = sun_y0;
    sun_vx[0] = sun_vx0;
    sun_vy[0] = sun_vy0;
    earth_x[0] = earth_x0;
    earth_y[0] = earth_y0;
    earth_vx[0] = earth_vx0;
    earth_vy[0] = earth_vy0;

    // Calculate the forces on the Sun and the Earth
    double sun_fx = 0;
    double sun_fy = 0;
    double earth_fx = 0;
    double earth_fy = 0;
    for (int i = 0; i < NUM_STEPS; i++) {
        // Calculate the distance between the Sun and the Earth
        double dx = earth_x[i] - sun_x[i];
        double dy = earth_y[i] - sun_y[i];
        double r = sqrt(dx * dx + dy * dy);

        // Calculate the force on the Earth due to the Sun
        earth_fx = -G * SUN_MASS * EARTH_MASS * dx / (r * r * r);
        earth_fy = -G * SUN_MASS * EARTH_MASS * dy / (r * r * r);

        // Calculate the force on the Sun due to the Earth
        sun_fx = -earth_fx;
        sun_fy = -earth_fy;

        // Update the positions and velocities of the Sun and the Earth
        sun_x[i + 1] = sun_x[i] + sun_vx[i] * DT + 0.5 * sun_fx * DT * DT / SUN_MASS;
        sun_y[i + 1] = sun_y[i] + sun_vy[i] * DT + 0.5 * sun_fy * DT * DT / SUN_MASS;
        sun_vx[i + 1] = sun_vx[i] + 0.5 * (sun_fx / SUN_MASS) * DT;
        sun_vy[i + 1] = sun_vy[i] + 0.5 * (sun_fy / SUN_MASS) * DT;
        earth_x[i + 1] = earth_x[i] + earth_vx[i] * DT + 0.5 * earth_fx * DT * DT / EARTH_MASS;
        earth_y[i + 1] = earth_y[i] + earth_vy[i] * DT + 0.5 * earth_fy * DT * DT / EARTH_MASS;
        earth_vx[i + 1] = earth_vx[i] + 0.5 * (earth_fx / EARTH_MASS) * DT;
        earth_vy[i + 1] = earth_vy[i] + 0.5 * (earth_fy / EARTH_MASS) * DT;
    }

    // Plot the positions of the Sun and the Earth
    for (int i = 0; i < NUM_STEPS; i++) {
        printf("%f %f %f %f\n", sun_x[i], sun_y[i], earth_x[i], earth_y[i]);
    }

    return 0;
}