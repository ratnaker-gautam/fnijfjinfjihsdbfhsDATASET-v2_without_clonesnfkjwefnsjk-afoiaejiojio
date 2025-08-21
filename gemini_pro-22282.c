//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// G is the gravitational constant, which is 6.674e-11 m^3 kg^-1 s^-2
const double G = 6.674e-11;

// Planet struct containing its mass, position, and velocity
typedef struct {
    double mass;
    double pos[3];
    double vel[3];
} Planet;

// Constants for the RK4 method
const double dt = 0.001;
const double c1 = 0.5;
const double c2 = 0.5;
const double c3 = 1.0;
const double c4 = 1.0;

// Function to calculate the gravitational force between two planets
void calc_force(Planet *p1, Planet *p2, double force[3]) {
    // Calculate the distance between the planets
    double dx = p2->pos[0] - p1->pos[0];
    double dy = p2->pos[1] - p1->pos[1];
    double dz = p2->pos[2] - p1->pos[2];
    double r3 = dx*dx + dy*dy + dz*dz;

    // Calculate the gravitational force
    double f = G * p1->mass * p2->mass / r3;

    // Assign the force to the output array
    force[0] = f * dx / sqrt(r3);
    force[1] = f * dy / sqrt(r3);
    force[2] = f * dz / sqrt(r3);
}

// Function to update the position and velocity of a planet using the RK4 method
void update_planet(Planet *p, double force[3]) {
    // Calculate the intermediate velocities
    double k1v[3], k2v[3], k3v[3], k4v[3];
    for (int i = 0; i < 3; i++) {
        k1v[i] = force[i] / p->mass;
        k2v[i] = force[i] / p->mass;
        k3v[i] = force[i] / p->mass;
        k4v[i] = force[i] / p->mass;
    }

    // Calculate the intermediate positions
    double k1r[3], k2r[3], k3r[3], k4r[3];
    for (int i = 0; i < 3; i++) {
        k1r[i] = p->vel[i];
        k2r[i] = p->vel[i] + c1 * dt * k1v[i];
        k3r[i] = p->vel[i] + c2 * dt * k2v[i];
        k4r[i] = p->vel[i] + c3 * dt * k3v[i];
    }

    // Update the position and velocity
    for (int i = 0; i < 3; i++) {
        p->pos[i] += dt * (k1r[i] + 2.0 * (k2r[i] + k3r[i]) + k4r[i]) / 6.0;
        p->vel[i] += dt * (k1v[i] + 2.0 * (k2v[i] + k3v[i]) + k4v[i]) / 6.0;
    }
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.0e24, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}}, // Sun
        {5.972e24, {0.0, 0.0, 1.5e11}, {0.0, 30000.0, 0.0}}, // Earth
        {0.6419e24, {0.0, 0.0, 2.4e11}, {0.0, 24000.0, 0.0}}, // Venus
        {1.899e27, {0.0, 0.0, -3.9e11}, {0.0, -23000.0, 0.0}}, // Jupiter
        {5.685e26, {0.0, 0.0, -2.8e11}, {0.0, -19000.0, 0.0}}, // Saturn
        {8.683e25, {0.0, 0.0, -1.5e11}, {0.0, -13000.0, 0.0}}, // Uranus
        {1.024e26, {0.0, 0.0, -7.7e10}, {0.0, -9000.0, 0.0}}, // Neptune
    };

    // Number of planets
    int num_planets = sizeof(planets) / sizeof(Planet);

    // Time step
    double time = 0.0;

    // Main loop
    while (time < 1.0e8) {
        // Update the forces
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                double force[3];
                calc_force(&planets[i], &planets[j], force);
                update_planet(&planets[i], force);
                update_planet(&planets[j], force);
            }
        }

        // Update the time
        time += dt;
    }

    // Print the final positions of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].pos[0], planets[i].pos[1], planets[i].pos[2]);
    }

    return 0;
}