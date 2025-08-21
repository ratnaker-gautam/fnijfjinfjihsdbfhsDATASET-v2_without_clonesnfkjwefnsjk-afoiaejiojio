//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11
#define MAX_BODIES 100
#define MAX_TIME 1000

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} body_t;

body_t bodies[MAX_BODIES];
int num_bodies;

void initialize_bodies() {
    // Set random masses, positions, and velocities for the bodies.
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].mass = (double)rand() / RAND_MAX * 10000.0;
        bodies[i].x = (double)rand() / RAND_MAX * 100000.0;
        bodies[i].y = (double)rand() / RAND_MAX * 100000.0;
        bodies[i].vx = (double)rand() / RAND_MAX * 100.0;
        bodies[i].vy = (double)rand() / RAND_MAX * 100.0;
    }
}

void calculate_forces() {
    // Calculate the gravitational force between each pair of bodies.
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
            double angle = atan2(dy, dx);
            bodies[i].vx += force * cos(angle) / bodies[i].mass;
            bodies[i].vy += force * sin(angle) / bodies[i].mass;
            bodies[j].vx -= force * cos(angle) / bodies[j].mass;
            bodies[j].vy -= force * sin(angle) / bodies[j].mass;
        }
    }
}

void update_positions() {
    // Update the positions of the bodies based on their velocities.
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx;
        bodies[i].y += bodies[i].vy;
    }
}

void print_bodies() {
    // Print the positions of the bodies to the console.
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: (%lf, %lf)\n", i, bodies[i].x, bodies[i].y);
    }
}

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Set the number of bodies.
    num_bodies = 10;

    // Initialize the bodies.
    initialize_bodies();

    // Simulate the gravity for a number of time steps.
    for (int t = 0; t < MAX_TIME; t++) {
        // Calculate the forces between the bodies.
        calculate_forces();

        // Update the positions of the bodies.
        update_positions();

        // Print the positions of the bodies to the console.
        print_bodies();
    }

    return 0;
}