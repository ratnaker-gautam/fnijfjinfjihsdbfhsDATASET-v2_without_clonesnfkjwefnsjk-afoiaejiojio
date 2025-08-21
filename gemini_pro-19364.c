//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Planet;

int main() {
    // Initialize the planets
    Planet planets[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
        {0.000003003, 0.3871, 0.0, 0.0, -12.25, 0.0, 0.0}, // Mercury
        {0.000003229, 0.7233, 0.0, 0.0, -10.82, 0.0, 0.0}, // Venus
        {0.000005974, 1.0, 0.0, 0.0, -9.69, 0.0, 0.0}, // Earth
        {0.000000330, 1.524, 0.0, 0.0, -6.20, 0.0, 0.0}, // Mars
        {0.000000095, 5.2, 0.0, 0.0, -1.31, 0.0, 0.0}, // Jupiter
        {0.000000026, 9.54, 0.0, 0.0, -0.78, 0.0, 0.0}, // Saturn
        {0.000000007, 19.22, 0.0, 0.0, -0.51, 0.0, 0.0}, // Uranus
        {0.000000005, 30.11, 0.0, 0.0, -0.41, 0.0, 0.0}  // Neptune
    };
    
    // Set the timestep
    double dt = 0.001;
    
    // Run the simulation for 10000 timesteps
    for (int i = 0; i < 10000; i++) {
        // Calculate the gravitational forces on each planet
        for (int j = 0; j < 9; j++) {
            for (int k = j + 1; k < 9; k++) {
                double dx = planets[k].x - planets[j].x;
                double dy = planets[k].y - planets[j].y;
                double dz = planets[k].z - planets[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = (6.674e-11 * planets[j].mass * planets[k].mass) / (r * r);
                planets[j].ax += f * dx / r;
                planets[j].ay += f * dy / r;
                planets[j].az += f * dz / r;
                planets[k].ax -= f * dx / r;
                planets[k].ay -= f * dy / r;
                planets[k].az -= f * dz / r;
            }
        }
        
        // Update the velocities and positions of the planets
        for (int j = 0; j < 9; j++) {
            planets[j].vx += planets[j].ax * dt;
            planets[j].vy += planets[j].ay * dt;
            planets[j].vz += planets[j].az * dt;
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }
    }
    
    // Print the final positions of the planets
    for (int j = 0; j < 9; j++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", j + 1, planets[j].x, planets[j].y, planets[j].z);
    }
    
    return 0;
}