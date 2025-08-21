//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11   // Gravitational constant
#define DT 0.001       // Time step
#define N 1000         // Number of particles

typedef struct {
    double mass;        // Mass
    double x, y;        // Position
    double vx, vy;      // Velocity
} Particle;

// Initialize particles
void init(Particle *p) {
    for (int i = 0; i < N; i++) {
        p[i].mass = 1.0;
        p[i].x = rand() % 1000;
        p[i].y = rand() % 1000;
        p[i].vx = rand() % 10;
        p[i].vy = rand() % 10;
    }
}

// Calculate the force on a particle
void calc_force(Particle *p) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            // Calculate the distance between particles
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dist = sqrt(dx*dx + dy*dy);

            // Calculate the force between particles
            double force = G * p[i].mass * p[j].mass / (dist*dist);

            // Calculate the force in x and y components
            double fx = force * dx / dist;
            double fy = force * dy / dist;

            // Update the forces on particles
            p[i].vx += fx / p[i].mass * DT;
            p[i].vy += fy / p[i].mass * DT;
            p[j].vx -= fx / p[j].mass * DT;
            p[j].vy -= fy / p[j].mass * DT;
        }
    }
}

// Update the position of the particles
void update(Particle *p) {
    for (int i = 0; i < N; i++) {
        p[i].x += p[i].vx * DT;
        p[i].y += p[i].vy * DT;
    }
}

// Main function
int main() {
    // Initialize particles
    Particle p[N];
    init(p);

    // Simulation loop
    for (int t = 0; t < 10000; t++) {
        // Calculate the force on each particle
        calc_force(p);

        // Update the position of each particle
        update(p);
    }

    return 0;
}