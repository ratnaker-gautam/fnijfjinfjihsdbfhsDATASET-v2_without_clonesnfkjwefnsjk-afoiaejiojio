//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define DT 0.01 // Time step
#define N 100 // Number of planets

typedef struct {
    double mass;
    double x, y, z; // Position
    double vx, vy, vz; // Velocity
} Planet;

Planet planets[N];

void init_planets() {
    for (int i = 0; i < N; i++) {
        planets[i].mass = rand() / (double)RAND_MAX; // Random mass
        planets[i].x = rand() / (double)RAND_MAX; // Random position
        planets[i].y = rand() / (double)RAND_MAX;
        planets[i].z = rand() / (double)RAND_MAX;
        planets[i].vx = 0; // Initial velocity is 0
        planets[i].vy = 0;
        planets[i].vz = 0;
    }
}

void update_forces() {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double dist = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * planets[i].mass * planets[j].mass / (dist * dist);
            double ax = force * dx / dist;
            double ay = force * dy / dist;
            double az = force * dz / dist;
            planets[i].vx += ax * DT;
            planets[i].vy += ay * DT;
            planets[i].vz += az * DT;
            planets[j].vx -= ax * DT;
            planets[j].vy -= ay * DT;
            planets[j].vz -= az * DT;
        }
    }
}

void update_positions() {
    for (int i = 0; i < N; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

int main() {
    init_planets();
    
    // Simulation loop
    for (int t = 0; t < 10000; t++) {
        update_forces();
        update_positions();
    }
    
    // Print the final positions of the planets
    for (int i = 0; i < N; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
    
    return 0;
}