//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67e-11

typedef struct {
    double mass;
    double radius;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

Planet planets[10];
int num_planets;

double distance(Planet *p1, Planet *p2) {
    return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2) + pow(p1->z - p2->z, 2));
}

void update_forces() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
        for (int j = 0; j < num_planets; j++) {
            if (i == j) continue;
            double d = distance(&planets[i], &planets[j]);
            double f = (G * planets[i].mass * planets[j].mass) / (d * d);
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            planets[i].vx += f * dx / d;
            planets[i].vy += f * dy / d;
            planets[i].vz += f * dz / d;
        }
    }
}

void update_positions() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
        planets[i].z += planets[i].vz;
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    num_planets = 3;
    planets[0] = (Planet) {1.0e24, 6.37e6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    planets[1] = (Planet) {5.97e24, 6.37e6, 1.5e8, 0.0, 0.0, 0.0, 30000.0, 0.0};
    planets[2] = (Planet) {0.642e24, 3.48e6, 3.0e8, 0.0, 0.0, 0.0, 24000.0, 0.0};

    for (int i = 0; i < 1000; i++) {
        update_forces();
        update_positions();
        print_planets();
    }

    return 0;
}