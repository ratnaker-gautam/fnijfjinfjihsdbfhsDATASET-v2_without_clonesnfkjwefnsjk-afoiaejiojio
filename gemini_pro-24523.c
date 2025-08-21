//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Universal gravitational constant
#define G 6.674e-11

// Earth's radius
#define EARTH_RADIUS 6.371e6

// Earth's mass
#define EARTH_MASS 5.972e24

// Time step
#define DT 3600

// Number of time steps
#define NSTEPS 1000

// Array of planets
struct planet {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
};

// Array of planets
struct planet planets[] = {
    {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, -2.4e11, -5.2e11, 1.9e11, 0, 0, 29290}, // Earth
    {0.6417e24, -5.79e11, -1.3e12, -5.3e11, 0, 0, 24080}, // Venus
    {1898e24, -2.3e11, -3.2e12, -6.5e11, 0, 0, 23370}, // Mars
    {5.685e26, -1.6e12, 1.1e12, -1.1e12, 0, 0, 13070}, // Jupiter
    {86.83e24, -1.8e12, 3.3e12, -2.6e12, 0, 0, 9630}, // Saturn
    {102.4e24, -2.7e12, 5.5e12, -4.4e12, 0, 0, 6430}, // Uranus
    {86.83e24, -3.6e12, 8.6e12, -6.1e12, 0, 0, 5430} // Neptune
};

// Main function
int main() {
    // Open a file to store the data
    FILE *fp = fopen("planets.txt", "w");
    
    // Simulate the motion of the planets
    for (int i = 0; i < NSTEPS; i++) {

        // Calculate the gravitational force on each planet
        for (int j = 0; j < 8; j++) {
            for (int k = j + 1; k < 8; k++) {
                double dx = planets[k].x - planets[j].x;
                double dy = planets[k].y - planets[j].y;
                double dz = planets[k].z - planets[j].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * planets[j].mass * planets[k].mass / (r * r);
                planets[j].vx += f * dx / r * DT;
                planets[j].vy += f * dy / r * DT;
                planets[j].vz += f * dz / r * DT;
                planets[k].vx -= f * dx / r * DT;
                planets[k].vy -= f * dy / r * DT;
                planets[k].vz -= f * dz / r * DT;
            }
        }

        // Update the positions of the planets
        for (int j = 0; j < 8; j++) {
            planets[j].x += planets[j].vx * DT;
            planets[j].y += planets[j].vy * DT;
            planets[j].z += planets[j].vz * DT;
        }
        
        // Write the data to the file
        fprintf(fp, "%lf %lf %lf\n", planets[0].x, planets[0].y, planets[0].z);
    }

    // Close the file
    fclose(fp);

    return 0;
}