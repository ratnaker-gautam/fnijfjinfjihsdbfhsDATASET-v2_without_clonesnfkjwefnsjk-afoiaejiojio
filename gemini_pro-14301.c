//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: introspective
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67408e-11    // Gravitational constant
#define AU 1.496e11      // Astronomical unit in meters
#define SEC_PER_DAY 86400 // Seconds per day

typedef struct Planet {
    double mass;         // Mass in kilograms
    double x, y, z;      // Position in meters
    double vx, vy, vz;   // Velocity in meters per second
} Planet;

int main() {
    // Initialize planets
    Planet planets[] = {
        {5.972e24, 0, 0, 0, 0, 0}, // Earth
        {1.899e27, 0, 0, AU, 0, 0}, // Sun
        {0.330e24, 0, AU, 0, 0, 29.78e3}, // Mercury
        {4.869e24, 0, -AU, 0, 0, 24.13e3}, // Venus
        {5.972e24, AU, 0, 0, 0, 30.3e3}, // Mars
        {1.898e27, -AU, 0, 0, 0, 13.07e3} // Jupiter
    };

    const int num_planets = sizeof(planets) / sizeof(Planet);

    // Time step
    const double dt = SEC_PER_DAY / 1000;

    // Number of days to simulate
    const int num_days = 100;

    // Open file for output
    FILE *fp = fopen("planets.csv", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write header
    fprintf(fp, "Time,EarthX,EarthY,EarthZ,SunX,SunY,SunZ,MercuryX,MercuryY,MercuryZ,VenusX,VenusY,VenusZ,MarsX,MarsY,MarsZ,JupiterX,JupiterY,JupiterZ\n");

    // Main simulation loop
    for (int day = 0; day < num_days; day++) {
        // Calculate accelerations
        for (int i = 0; i < num_planets; i++) {
            planets[i].vx = planets[i].vy = planets[i].vz = 0;
            for (int j = 0; j < num_planets; j++) {
                if (i == j) continue;

                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;
                double dist = sqrt(dx * dx + dy * dy + dz * dz);

                double acc = G * planets[j].mass / (dist * dist * dist);

                planets[i].vx += acc * dx;
                planets[i].vy += acc * dy;
                planets[i].vz += acc * dz;
            }
        }

        // Update positions and velocities
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        // Write positions to file
        fprintf(fp, "%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f\n",
                day,
                planets[0].x / AU, planets[0].y / AU, planets[0].z / AU,
                planets[1].x / AU, planets[1].y / AU, planets[1].z / AU,
                planets[2].x / AU, planets[2].y / AU, planets[2].z / AU,
                planets[3].x / AU, planets[3].y / AU, planets[3].z / AU,
                planets[4].x / AU, planets[4].y / AU, planets[4].z / AU,
                planets[5].x / AU, planets[5].y / AU, planets[5].z / AU);
    }

    // Close file
    fclose(fp);

    return EXIT_SUCCESS;
}