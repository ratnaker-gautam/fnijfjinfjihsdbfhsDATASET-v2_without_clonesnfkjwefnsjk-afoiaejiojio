//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

const double G = 6.67408e-11;
const double dt = 1e-3;

int main() {
    srand(time(NULL));

    int n = 1000;
    Particle particles[n];

    for (int i = 0; i < n; i++) {
        particles[i].mass = 1e-3;
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].z = rand() % 100;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
    }

    for (int t = 0; t < 10000; t++) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dz = particles[i].z - particles[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * particles[i].mass * particles[j].mass / (r * r * r);
                particles[i].ax += f * dx / r;
                particles[i].ay += f * dy / r;
                particles[i].az += f * dz / r;
                particles[j].ax -= f * dx / r;
                particles[j].ay -= f * dy / r;
                particles[j].az -= f * dz / r;
            }
        }

        for (int i = 0; i < n; i++) {
            particles[i].vx += particles[i].ax * dt;
            particles[i].vy += particles[i].ay * dt;
            particles[i].vz += particles[i].az * dt;
            particles[i].x += particles[i].vx * dt;
            particles[i].y += particles[i].vy * dt;
            particles[i].z += particles[i].vz * dt;
            particles[i].ax = 0;
            particles[i].ay = 0;
            particles[i].az = 0;
        }
    }

    return 0;
}