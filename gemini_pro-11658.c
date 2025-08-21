//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

const double G = 6.67408e-11; // Gravitational constant in m^3 kg^-1 s^-2
typedef struct {
    double mass; // in kg
    double x, y, z; // in m
    double vx, vy, vz; // in m/s
} Body;

int main() {
    // Initialize the solar system
    Body sun = { 1.989e30, 0, 0, 0, 0, 0 };
    Body earth = { 5.972e24, 1.5e11, 0, 0, 0, 30000 };
    Body moon = { 7.348e22, 3.844e8, 0, 0, 0, 1022 };

    // Set the simulation parameters
    double dt = 3600; // in s
    int num_steps = 10000;

    // Initialize the accelerations
    double ax_sun = 0, ay_sun = 0, az_sun = 0;
    double ax_earth = G * sun.mass / pow(earth.x - sun.x, 3) * (sun.x - earth.x);
    double ay_earth = G * sun.mass / pow(earth.y - sun.y, 3) * (sun.y - earth.y);
    double az_earth = G * sun.mass / pow(earth.z - sun.z, 3) * (sun.z - earth.z);
    double ax_moon = G * earth.mass / pow(earth.x - moon.x, 3) * (earth.x - moon.x) + G * sun.mass / pow(moon.x - sun.x, 3) * (sun.x - moon.x);
    double ay_moon = G * earth.mass / pow(earth.y - moon.y, 3) * (earth.y - moon.y) + G * sun.mass / pow(moon.y - sun.y, 3) * (sun.y - moon.y);
    double az_moon = G * earth.mass / pow(earth.z - moon.z, 3) * (earth.z - moon.z) + G * sun.mass / pow(moon.z - sun.z, 3) * (sun.z - moon.z);

    // Integrate the equations of motion using the leapfrog method
    for (int i = 0; i < num_steps; i++) {
        // Update the positions
        earth.x += earth.vx * dt;
        earth.y += earth.vy * dt;
        earth.z += earth.vz * dt;
        moon.x += moon.vx * dt;
        moon.y += moon.vy * dt;
        moon.z += moon.vz * dt;

        // Update the accelerations
        ax_earth = G * sun.mass / pow(earth.x - sun.x, 3) * (sun.x - earth.x);
        ay_earth = G * sun.mass / pow(earth.y - sun.y, 3) * (sun.y - earth.y);
        az_earth = G * sun.mass / pow(earth.z - sun.z, 3) * (sun.z - earth.z);
        ax_moon = G * earth.mass / pow(earth.x - moon.x, 3) * (earth.x - moon.x) + G * sun.mass / pow(moon.x - sun.x, 3) * (sun.x - moon.x);
        ay_moon = G * earth.mass / pow(earth.y - moon.y, 3) * (earth.y - moon.y) + G * sun.mass / pow(moon.y - sun.y, 3) * (sun.y - moon.y);
        az_moon = G * earth.mass / pow(earth.z - moon.z, 3) * (earth.z - moon.z) + G * sun.mass / pow(moon.z - sun.z, 3) * (sun.z - moon.z);

        // Update the velocities
        earth.vx += 0.5 * (ax_earth + ax_sun) * dt;
        earth.vy += 0.5 * (ay_earth + ay_sun) * dt;
        earth.vz += 0.5 * (az_earth + az_sun) * dt;
        moon.vx += 0.5 * (ax_moon + ax_earth) * dt;
        moon.vy += 0.5 * (ay_moon + ay_earth) * dt;
        moon.vz += 0.5 * (az_moon + az_earth) * dt;
    }

    // Print the final positions
    printf("Final positions:\n");
    printf("Sun: %.2f, %.2f, %.2f\n", sun.x, sun.y, sun.z);
    printf("Earth: %.2f, %.2f, %.2f\n", earth.x, earth.y, earth.z);
    printf("Moon: %.2f, %.2f, %.2f\n", moon.x, moon.y, moon.z);

    return 0;
}