//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)
#define N 100 // Number of particles
#define DT 0.01 // Time step (s)

typedef struct {
    double m; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} particle;

int main() {
    // Initialize the particles
    particle particles[N];
    for (int i = 0; i < N; i++) {
        particles[i].m = 1000.0; // Mass (kg)
        particles[i].x = 0.0; // Position (m)
        particles[i].y = 0.0; // Position (m)
        particles[i].vx = 0.0; // Velocity (m/s)
        particles[i].vy = 0.0; // Velocity (m/s)
    }

    // Simulate the gravity
    for (int t = 0; t < 1000; t++) {
        // Calculate the forces on the particles
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double f = G * particles[i].m * particles[j].m / (r * r);
                double ax = f * dx / r;
                double ay = f * dy / r;
                particles[i].vx += ax * DT;
                particles[i].vy += ay * DT;
                particles[j].vx -= ax * DT;
                particles[j].vy -= ay * DT;
            }
        }

        // Update the positions of the particles
        for (int i = 0; i < N; i++) {
            particles[i].x += particles[i].vx * DT;
            particles[i].y += particles[i].vy * DT;
        }

        // Print the positions of the particles
        for (int i = 0; i < N; i++) {
            printf("%f %f\n", particles[i].x, particles[i].y);
        }
        printf("\n");
    }

    return 0;
}