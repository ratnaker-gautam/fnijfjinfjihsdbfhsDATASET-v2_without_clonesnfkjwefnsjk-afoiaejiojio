//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

double distance(Planet a, Planet b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double dz = a.z - b.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

void update_forces(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dist = distance(planets[i], planets[j]);
            double force = (planets[i].mass * planets[j].mass) / (dist * dist);
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dz = planets[i].z - planets[j].z;
            planets[i].vx += force * dx / dist;
            planets[i].vy += force * dy / dist;
            planets[i].vz += force * dz / dist;
            planets[j].vx -= force * dx / dist;
            planets[j].vy -= force * dy / dist;
            planets[j].vz -= force * dz / dist;
        }
    }
}

void update_positions(Planet *planets, int n, double dt) {
    for (int i = 0; i < n; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

int main() {
    int n = 10;
    Planet planets[n];

    for (int i = 0; i < n; i++) {
        planets[i].mass = 1.0;
        planets[i].x = 0.0;
        planets[i].y = 0.0;
        planets[i].z = 0.0;
        planets[i].vx = 0.0;
        planets[i].vy = 0.0;
        planets[i].vz = 0.0;
    }

    double dt = 0.001;
    int steps = 10000;

    for (int i = 0; i < steps; i++) {
        update_forces(planets, n);
        update_positions(planets, n, dt);
    }

    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}