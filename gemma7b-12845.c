//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: retro
#include <stdio.h>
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

CelestialBody bodies[100];

void update_positions() {
    for (int i = 0; i < 100; i++) {
        double acc_x = 0.0;
        double acc_y = 0.0;
        double acc_z = 0.0;
        for (int j = 0; j < 100; j++) {
            if (i != j) {
                double dx = bodies[i].x - bodies[j].x;
                double dy = bodies[i].y - bodies[j].y;
                double dz = bodies[i].z - bodies[j].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * bodies[i].mass * bodies[j].mass / distance * distance;
                acc_x += force * dx / bodies[i].mass;
                acc_y += force * dy / bodies[i].mass;
                acc_z += force * dz / bodies[i].mass;
            }
        }
        bodies[i].vx += acc_x * 0.01;
        bodies[i].vy += acc_y * 0.01;
        bodies[i].vz += acc_z * 0.01;
        bodies[i].x += bodies[i].vx * 0.01;
        bodies[i].y += bodies[i].vy * 0.01;
        bodies[i].z += bodies[i].vz * 0.01;
    }
}

int main() {
    // Initialize the celestial bodies
    for (int i = 0; i < 100; i++) {
        strcpy(bodies[i].name, "Unknown");
        bodies[i].mass = 1.0;
        bodies[i].x = 0.0;
        bodies[i].y = 0.0;
        bodies[i].z = 0.0;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
        bodies[i].vz = 0.0;
    }

    // Simulate the universe for 100 steps
    for (int t = 0; t < 100; t++) {
        update_positions();
    }

    // Print the final positions of the celestial bodies
    for (int i = 0; i < 100; i++) {
        printf("%s: (%f, %f, %f)\n", bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}