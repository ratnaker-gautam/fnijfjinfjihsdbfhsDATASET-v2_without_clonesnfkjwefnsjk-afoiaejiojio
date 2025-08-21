//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11  // Gravitational constant (N m^2 kg^-2)
#define DT 3600.0      // Time step (s)
#define N 1000         // Number of particles

typedef struct {
    double m;       // Mass (kg)
    double r[3];    // Position (m)
    double v[3];    // Velocity (m/s)
} Body;

void update(Body *bodies, int n) {
    double F[3][N];  // Force on each particle (N)
    
    // Calculate the force on each particle due to every other particle.
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx[3];  // Displacement between particles (m)
            double dr;     // Magnitude of displacement (m)
            
            // Calculate the displacement between the particles.
            for (int k = 0; k < 3; k++) {
                dx[k] = bodies[j].r[k] - bodies[i].r[k];
            }
            
            // Calculate the magnitude of the displacement.
            dr = sqrt(dx[0] * dx[0] + dx[1] * dx[1] + dx[2] * dx[2]);
            
            // Calculate the force on particle i due to particle j.
            for (int k = 0; k < 3; k++) {
                F[k][i] += G * bodies[i].m * bodies[j].m * dx[k] / (dr * dr * dr);
                F[k][j] -= G * bodies[i].m * bodies[j].m * dx[k] / (dr * dr * dr);
            }
        }
    }
    
    // Update the velocity and position of each particle.
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < 3; k++) {
            bodies[i].v[k] += F[k][i] * DT / bodies[i].m;
            bodies[i].r[k] += bodies[i].v[k] * DT;
        }
    }
}

int main() {
    // Initialize the bodies.
    Body bodies[N];
    
    // Set the initial conditions for the Sun.
    bodies[0].m = 1.989e30;  // Mass of the Sun (kg)
    for (int k = 0; k < 3; k++) {
        bodies[0].r[k] = 0.0;
        bodies[0].v[k] = 0.0;
    }
    
    // Set the initial conditions for the planets.
    for (int i = 1; i < N; i++) {
        bodies[i].m = 5.972e24;  // Mass of the Earth (kg)
        for (int k = 0; k < 3; k++) {
            bodies[i].r[k] = i * 1e11 * sin(i * M_PI / 180.0);  // Random position (m)
            bodies[i].v[k] = i * 1e4 * cos(i * M_PI / 180.0);  // Random velocity (m/s)
        }
    }
    
    // Update the bodies over a period of time.
    for (int t = 0; t < 100000; t++) {
        update(bodies, N);
    }
    
    // Print the final positions of the planets.
    for (int i = 1; i < N; i++) {
        printf("Planet %d: (%e, %e, %e)\n", i, bodies[i].r[0], bodies[i].r[1], bodies[i].r[2]);
    }
    
    return 0;
}