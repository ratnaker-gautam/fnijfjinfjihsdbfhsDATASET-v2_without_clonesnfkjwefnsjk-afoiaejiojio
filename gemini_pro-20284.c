//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define DT 1000 // Time step (s)
#define N 1000 // Number of particles

typedef struct {
    double m; // Mass (kg)
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
} particle;

particle particles[N];

void init_particles() {
    for (int i = 0; i < N; i++) {
        particles[i].m = 1e24; // Random mass (kg)
        particles[i].x = (double)rand() / RAND_MAX * 1e12; // Random position (m)
        particles[i].y = (double)rand() / RAND_MAX * 1e12; // Random position (m)
        particles[i].z = (double)rand() / RAND_MAX * 1e12; // Random position (m)
        particles[i].vx = 0; // Random velocity (m/s)
        particles[i].vy = 0; // Random velocity (m/s)
        particles[i].vz = 0; // Random velocity (m/s)
    }
}

void update_velocities() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            
            double a = G * particles[j].m / (r * r);
            
            particles[i].vx += a * dx / r * DT;
            particles[i].vy += a * dy / r * DT;
            particles[i].vz += a * dz / r * DT;
        }
    }
}

void update_positions() {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

int main() {
    init_particles();
    
    for (int t = 0; t < 1000; t++) {
        update_velocities();
        update_positions();
        
        printf("Time: %d\n", t * DT);
        for (int i = 0; i < N; i++) {
            printf("Particle %d: (%.2e, %.2e, %.2e)\n", i, particles[i].x, particles[i].y, particles[i].z);
        }
        
        printf("\n");
    }
    
    return 0;
}