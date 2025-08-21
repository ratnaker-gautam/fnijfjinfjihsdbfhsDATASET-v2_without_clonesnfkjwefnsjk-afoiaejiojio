//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: minimalist
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11

typedef struct CelestialBody {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

int main() {
    // Define an array of celestial bodies
    CelestialBody bodies[] = {
        {1e10, 0, 0, 0, 0, 0, 0},
        {2e10, 1, 0, 0, 0, 0, 0},
        {3e10, 0, 1, 0, 0, 0, 0},
        {4e10, 0, 0, 1, 0, 0, 0}
    };

    // Simulate gravity for a given time
    double time = 0;
    while (time < 10) {
        // Calculate the acceleration of each body due to the gravitational force of the other bodies
        for (int i = 0; i < 4; i++) {
            double ax = 0;
            double ay = 0;
            double az = 0;
            for (int j = 0; j < 4; j++) {
                if (i != j) {
                    double dx = bodies[j].x - bodies[i].x;
                    double dy = bodies[j].y - bodies[i].y;
                    double dz = bodies[j].z - bodies[i].z;
                    double distance = sqrt(dx * dx + dy * dy + dz * dz);
                    double force = G * bodies[j].mass * bodies[i].mass / distance * distance;
                    ax += force * dx / bodies[i].mass;
                    ay += force * dy / bodies[i].mass;
                    az += force * dz / bodies[i].mass;
                }
            }

            // Update the acceleration and position of each body
            bodies[i].vx += ax * time;
            bodies[i].vy += ay * time;
            bodies[i].vz += az * time;
            bodies[i].x += bodies[i].vx * time;
            bodies[i].y += bodies[i].vy * time;
            bodies[i].z += bodies[i].vz * time;
        }

        // Update the time
        time++;
    }

    // Print the final positions of the bodies
    for (int i = 0; i < 4; i++) {
        printf("Body %d: (%f, %f, %f)\n", i + 1, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}