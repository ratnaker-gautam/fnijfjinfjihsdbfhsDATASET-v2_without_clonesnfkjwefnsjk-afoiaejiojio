//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 100.0 // Time step (s)

typedef struct {
    double m; // Mass (kg)
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
    double ax, ay, az; // Acceleration (m/s^2)
} Particle;

int main() {
    // Create an array of particles
    int n = 100;
    Particle particles[n];

    // Initialize the particles
    for (int i = 0; i < n; i++) {
        particles[i].m = rand() % 1000 + 1; // Mass (kg)
        particles[i].x = rand() % 1000000; // Position (m)
        particles[i].y = rand() % 1000000; // Position (m)
        particles[i].z = rand() % 1000000; // Position (m)
        particles[i].vx = 0; // Velocity (m/s)
        particles[i].vy = 0; // Velocity (m/s)
        particles[i].vz = 0; // Velocity (m/s)
        particles[i].ax = 0; // Acceleration (m/s^2)
        particles[i].ay = 0; // Acceleration (m/s^2)
        particles[i].az = 0; // Acceleration (m/s^2)
    }

    // Simulate the gravity
    for (int t = 0; t < 10000; t++) {
        // Calculate the acceleration of each particle
        for (int i = 0; i < n; i++) {
            double ax = 0, ay = 0, az = 0;
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                ax += G * particles[j].m * dx / (r * r * r);
                ay += G * particles[j].m * dy / (r * r * r);
                az += G * particles[j].m * dz / (r * r * r);
            }
            particles[i].ax = ax;
            particles[i].ay = ay;
            particles[i].az = az;
        }

        // Update the velocity of each particle
        for (int i = 0; i < n; i++) {
            particles[i].vx += particles[i].ax * DT;
            particles[i].vy += particles[i].ay * DT;
            particles[i].vz += particles[i].az * DT;
        }

        // Update the position of each particle
        for (int i = 0; i < n; i++) {
            particles[i].x += particles[i].vx * DT;
            particles[i].y += particles[i].vy * DT;
            particles[i].z += particles[i].vz * DT;
        }
    }

    // Print the positions of the particles
    for (int i = 0; i < n; i++) {
        printf("%d %f %f %f\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}