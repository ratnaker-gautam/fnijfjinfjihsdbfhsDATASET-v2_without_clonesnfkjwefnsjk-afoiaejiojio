//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {
    Planet planets[4] = {
        {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.97e24, 1.52e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.643e24, 2.28e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.9e24, 5.20e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    double dt = 0.01;
    double t = 0.0;

    for (int i = 0; i < 1000; i++) {
        // Calculate acceleration for each planet
        for (int j = 0; j < 4; j++) {
            double ax = 0.0;
            double ay = 0.0;
            double az = 0.0;

            for (int k = 0; k < 4; k++) {
                if (k != j) {
                    double dx = planets[k].x - planets[j].x;
                    double dy = planets[k].y - planets[j].y;
                    double dz = planets[k].z - planets[j].z;

                    double distance = sqrt(dx * dx + dy * dy + dz * dz);
                    double force = G * planets[k].mass * planets[j].mass / distance * distance;

                    ax += force * dx / planets[j].mass;
                    ay += force * dy / planets[j].mass;
                    az += force * dz / planets[j].mass;
                }
            }

            planets[j].vx += ax * dt;
            planets[j].vy += ay * dt;
            planets[j].vz += az * dt;
        }

        // Update positions and velocities
        for (int j = 0; j < 4; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }

        t += dt;
    }

    // Print final positions
    for (int i = 0; i < 4; i++) {
        printf("%s position at t = %.2lf: (%.2lf, %.2lf, %.2lf)\n", planets[i].name, t, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}