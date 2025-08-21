//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11   // Gravitational constant (N m^2 kg^-2)
#define DT 86400.0    // Time step (s)
#define NUM_BODIES 10 // Number of bodies

// Body structure
typedef struct {
    double mass;       // Mass (kg)
    double x;          // X-position (m)
    double y;          // Y-position (m)
    double vx;         // X-velocity (m/s)
    double vy;         // Y-velocity (m/s)
} Body;

// Function to calculate the force between two bodies
void calculate_force(Body *body1, Body *body2) {
    // Calculate the distance between the bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force between the bodies
    double f = G * body1->mass * body2->mass / (r * r);

    // Calculate the direction of the force
    double theta = atan2(dy, dx);

    // Apply the force to the bodies
    body1->vx += f * cos(theta) / body1->mass * DT;
    body1->vy += f * sin(theta) / body1->mass * DT;
    body2->vx -= f * cos(theta) / body2->mass * DT;
    body2->vy -= f * sin(theta) / body2->mass * DT;
}

// Function to update the positions and velocities of the bodies
void update_bodies(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        // Update the positions of the bodies
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;

        // Update the velocities of the bodies
        for (int j = 0; j < num_bodies; j++) {
            if (i != j) {
                calculate_force(&bodies[i], &bodies[j]);
            }
        }
    }
}

// Function to print the positions of the bodies to a file
void print_positions(Body *bodies, int num_bodies, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_bodies; i++) {
        fprintf(fp, "%.2f %.2f\n", bodies[i].x, bodies[i].y);
    }

    fclose(fp);
}

// Main function
int main() {
    // Create an array of bodies
    Body bodies[NUM_BODIES];

    // Initialize the bodies
    bodies[0].mass = 1e30;    // Sun
    bodies[0].x = 0.0;
    bodies[0].y = 0.0;
    bodies[0].vx = 0.0;
    bodies[0].vy = 0.0;

    bodies[1].mass = 1e24;    // Mercury
    bodies[1].x = 5.79e10;
    bodies[1].y = 0.0;
    bodies[1].vx = 0.0;
    bodies[1].vy = 47.4e3;

    bodies[2].mass = 4.86e24; // Venus
    bodies[2].x = 1.08e11;
    bodies[2].y = 0.0;
    bodies[2].vx = 0.0;
    bodies[2].vy = 35.0e3;

    bodies[3].mass = 5.97e24; // Earth
    bodies[3].x = 1.5e11;
    bodies[3].y = 0.0;
    bodies[3].vx = 0.0;
    bodies[3].vy = 30.0e3;

    bodies[4].mass = 6.42e23; // Mars
    bodies[4].x = 2.28e11;
    bodies[4].y = 0.0;
    bodies[4].vx = 0.0;
    bodies[4].vy = 24.1e3;

    bodies[5].mass = 1.89e27; // Jupiter
    bodies[5].x = 7.78e11;
    bodies[5].y = 0.0;
    bodies[5].vx = 0.0;
    bodies[5].vy = 13.1e3;

    bodies[6].mass = 5.68e26; // Saturn
    bodies[6].x = 1.43e12;
    bodies[6].y = 0.0;
    bodies[6].vx = 0.0;
    bodies[6].vy = 9.7e3;

    bodies[7].mass = 8.68e25; // Uranus
    bodies[7].x = 2.87e12;
    bodies[7].y = 0.0;
    bodies[7].vx = 0.0;
    bodies[7].vy = 6.8e3;

    bodies[8].mass = 1.02e26; // Neptune
    bodies[8].x = 4.5e12;
    bodies[8].y = 0.0;
    bodies[8].vx = 0.0;
    bodies[8].vy = 5.5e3;

    bodies[9].mass = 1.3e22;  // Pluto
    bodies[9].x = 5.91e12;
    bodies[9].y = 0.0;
    bodies[9].vx = 0.0;
    bodies[9].vy = 4.7e3;

    // Run the simulation
    for (int i = 0; i < 10000; i++) {
        update_bodies(bodies, NUM_BODIES);
        if (i % 100 == 0) {
            print_positions(bodies, NUM_BODIES, "positions.txt");
        }
    }

    return 0;
}