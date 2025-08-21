//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: automated
/*
 * C Planet Gravity Simulation Example Program
 *
 * This program simulates the gravitational interaction between two planets.
 * The program takes two masses, a distance between the planets, and a time step.
 * It then calculates the acceleration of each planet due to the other planet and updates the positions and velocities of the planets accordingly.
 *
 * The program then repeats this process for a set number of time steps and prints out the final positions and velocities of the planets.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants
const double G = 6.67408e-11; // Gravitational constant
const double dt = 1.0; // Time step

// Define the structs
struct planet {
    double mass;
    double pos[3];
    double vel[3];
};

// Define the functions
void init_planet(struct planet *p, double mass, double pos[3], double vel[3]) {
    p->mass = mass;
    p->pos[0] = pos[0];
    p->pos[1] = pos[1];
    p->pos[2] = pos[2];
    p->vel[0] = vel[0];
    p->vel[1] = vel[1];
    p->vel[2] = vel[2];
}

void print_planet(struct planet *p) {
    printf("Position: (%f, %f, %f)\n", p->pos[0], p->pos[1], p->pos[2]);
    printf("Velocity: (%f, %f, %f)\n", p->vel[0], p->vel[1], p->vel[2]);
}

double calc_force(struct planet *p1, struct planet *p2) {
    double r[3];
    double r_mag;

    // Calculate the distance between the two planets
    r[0] = p2->pos[0] - p1->pos[0];
    r[1] = p2->pos[1] - p1->pos[1];
    r[2] = p2->pos[2] - p1->pos[2];
    r_mag = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);

    // Calculate the force between the two planets
    return G * p1->mass * p2->mass / (r_mag * r_mag);
}

void update_planet(struct planet *p, double force[3], double time) {
    // Update the velocity of the planet
    p->vel[0] += force[0] * time;
    p->vel[1] += force[1] * time;
    p->vel[2] += force[2] * time;

    // Update the position of the planet
    p->pos[0] += p->vel[0] * time;
    p->pos[1] += p->vel[1] * time;
    p->pos[2] += p->vel[2] * time;
}

// Main function
int main() {
    // Initialize the two planets
    struct planet planet1, planet2;
    init_planet(&planet1, 1.0, (double[]){0.0, 0.0, 0.0}, (double[]){0.0, 0.0, 0.0});
    init_planet(&planet2, 1.0, (double[]){1.0, 0.0, 0.0}, (double[]){0.0, 0.0, 0.0});

    // Simulate the gravitational interaction between the two planets
    for (int i = 0; i < 100; i++) {
        // Calculate the force between the two planets
        double force[3];
        force[0] = calc_force(&planet1, &planet2);
        force[1] = calc_force(&planet2, &planet1);
        force[2] = 0.0;

        // Update the positions and velocities of the two planets
        update_planet(&planet1, force, dt);
        update_planet(&planet2, force, dt);
    }

    // Print out the final positions and velocities of the two planets
    print_planet(&planet1);
    print_planet(&planet2);

    return 0;
}