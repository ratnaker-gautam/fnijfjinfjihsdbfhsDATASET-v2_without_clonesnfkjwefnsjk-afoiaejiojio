//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PLANETS 100
#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

Planet planets[MAX_PLANETS];
int num_planets;

void add_planet(double mass, double x, double y, double z, double vx, double vy, double vz) {
    if (num_planets >= MAX_PLANETS) {
        fprintf(stderr, "Error: Too many planets!\n");
        exit(1);
    }

    planets[num_planets].mass = mass;
    planets[num_planets].x = x;
    planets[num_planets].y = y;
    planets[num_planets].z = z;
    planets[num_planets].vx = vx;
    planets[num_planets].vy = vy;
    planets[num_planets].vz = vz;

    num_planets++;
}

void calculate_forces() {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;

            double r = sqrt(dx * dx + dy * dy + dz * dz);

            double f = G * planets[i].mass * planets[j].mass / (r * r);

            double fx = f * dx / r;
            double fy = f * dy / r;
            double fz = f * dz / r;

            planets[i].vx += fx / planets[i].mass * 0.05;
            planets[i].vy += fy / planets[i].mass * 0.05;
            planets[i].vz += fz / planets[i].mass * 0.05;

            planets[j].vx -= fx / planets[j].mass * 0.05;
            planets[j].vy -= fy / planets[j].mass * 0.05;
            planets[j].vz -= fz / planets[j].mass * 0.05;
        }
    }
}

void update_positions() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * 0.05;
        planets[i].y += planets[i].vy * 0.05;
        planets[i].z += planets[i].vz * 0.05;
    }
}

int main() {
    add_planet(1e24, 0, 0, 0, 0, 0, 0);
    add_planet(1e22, 1e11, 0, 0, 0, 1e3, 0);
    add_planet(1e21, -1e11, 0, 0, 0, -1e3, 0);

    for (int i = 0; i < 100000; i++) {
        calculate_forces();
        update_positions();
    }

    for (int i = 0; i < num_planets; i++) {
        printf("%f %f %f\n", planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}