//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double mass;
} Body;

#define N_BODIES 8  // Sun, Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus

// Gravitational constant in AU^3/(Msun*day^2)
#define G 6.67408e-11

void update_forces(Body *bodies, int n_bodies) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        for (int j = 0; j < n_bodies; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r2 = dx*dx + dy*dy + dz*dz;
            double r = sqrt(r2);
            double force = G * bodies[i].mass * bodies[j].mass / r2;
            bodies[i].vx += force * dx / r;
            bodies[i].vy += force * dy / r;
            bodies[i].vz += force * dz / r;
        }
    }
}

void update_positions(Body *bodies, int n_bodies, double dt) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    // Initialize the bodies
    Body bodies[N_BODIES] = {
        // Sun
        {0, 0, 0, 0, 0, 0, 1.989e30},
        // Mercury
        {0.387e12, 0, 0, 0, -47.4e3, 0, 3.301e23},
        // Venus
        {0.723e12, 0, 0, 0, -35.0e3, 0, 4.867e24},
        // Earth
        {1.000e12, 0, 0, 0, -30.0e3, 0, 5.972e24},
        // Mars
        {1.524e12, 0, 0, 0, -24.1e3, 0, 6.417e23},
        // Jupiter
        {5.203e12, 0, 0, 0, -13.1e3, 0, 1.899e27},
        // Saturn
        {9.539e12, 0, 0, 0, -9.6e3, 0, 5.685e26},
        // Uranus
        {1.922e13, 0, 0, 0, -6.8e3, 0, 8.683e25},
    };
    
    // Open an output file
    FILE *fp = fopen("solar_system.csv", "w");
    
    // Run the simulation for 1000 days
    for (int i = 0; i < 1000; i++) {
        // Calculate the forces on the bodies
        update_forces(bodies, N_BODIES);
        
        // Update the positions of the bodies
        update_positions(bodies, N_BODIES, 1e3);
        
        // Write the positions of the bodies to the file
        fprintf(fp, "%d", i);
        for (int j = 0; j < N_BODIES; j++) {
            fprintf(fp, ",%e,%e,%e", bodies[j].x, bodies[j].y, bodies[j].z);
        }
        fprintf(fp, "\n");
    }
    
    // Close the file
    fclose(fp);

    printf("Simulation complete! Check the file 'solar_system.csv' for the results.\n");
    return 0;
}