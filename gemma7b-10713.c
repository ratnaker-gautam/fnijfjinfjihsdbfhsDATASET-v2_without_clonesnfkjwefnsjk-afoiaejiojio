//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialBody {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

CelestialBody celestial_bodies[] = {
    {"Sun", 1e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 5.972e24, -1.518e11, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.643e24, -2.48e11, 0.0, 0.0, 0.0, 0.0, 0.0}
};

int main() {
    int i;
    for (i = 0; i < 3; i++) {
        double acceleration_x = 0.0;
        double acceleration_y = 0.0;
        double acceleration_z = 0.0;

        // Calculate acceleration due to gravity for each body
        for (int j = 0; j < 3; j++) {
            if (i != j) {
                double dx = celestial_bodies[j].x - celestial_bodies[i].x;
                double dy = celestial_bodies[j].y - celestial_bodies[i].y;
                double dz = celestial_bodies[j].z - celestial_bodies[i].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * celestial_bodies[j].mass * celestial_bodies[i].mass / distance * distance;

                acceleration_x += force * dx / celestial_bodies[i].mass;
                acceleration_y += force * dy / celestial_bodies[i].mass;
                acceleration_z += force * dz / celestial_bodies[i].mass;
            }
        }

        // Update velocity and position of each body
        celestial_bodies[i].vx += acceleration_x * 0.01;
        celestial_bodies[i].vy += acceleration_y * 0.01;
        celestial_bodies[i].vz += acceleration_z * 0.01;

        celestial_bodies[i].x += celestial_bodies[i].vx * 0.01;
        celestial_bodies[i].y += celestial_bodies[i].vy * 0.01;
        celestial_bodies[i].z += celestial_bodies[i].vz * 0.01;
    }

    return 0;
}