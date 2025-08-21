//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} Particle;

int main() {
    Particle particles[10];
    particles[0].mass = 1.0e3;
    particles[0].x = 0.0;
    particles[0].y = 0.0;
    particles[0].z = 0.0;

    particles[1].mass = 2.0e3;
    particles[1].x = 1.0;
    particles[1].y = 0.0;
    particles[1].z = 0.0;

    particles[2].mass = 3.0e3;
    particles[2].x = 2.0;
    particles[2].y = 0.0;
    particles[2].z = 0.0;

    double t = 0.0;
    double dt = 0.01;

    while (t < 10.0) {
        for (int i = 0; i < 10; i++) {
            double ax = 0.0;
            double ay = 0.0;
            double az = 0.0;

            for (int j = 0; j < 10; j++) {
                if (i != j) {
                    double dx = particles[j].x - particles[i].x;
                    double dy = particles[j].y - particles[i].y;
                    double dz = particles[j].z - particles[i].z;

                    double distance = sqrt(dx * dx + dy * dy + dz * dz);

                    ax += G * particles[j].mass * dx / distance * distance;
                    ay += G * particles[j].mass * dy / distance * distance;
                    az += G * particles[j].mass * dz / distance * distance;
                }
            }

            particles[i].x += ax * dt;
            particles[i].y += ay * dt;
            particles[i].z += az * dt;
        }

        t += dt;
    }

    for (int i = 0; i < 10; i++) {
        printf("Particle %d: x = %.2f, y = %.2f, z = %.2f\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}