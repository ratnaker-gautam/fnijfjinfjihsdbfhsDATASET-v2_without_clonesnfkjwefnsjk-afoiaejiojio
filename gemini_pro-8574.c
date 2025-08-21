//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double mass;
    char *name;
} Planet;

Planet planets[] = {
    {0, 0, 0, 0, 0, 0, 1.989e30, "Sun"},
    {57.9e9, 0, 0, 0, 35e3, 0, 3.3e23, "Mercury"},
    {108.2e9, 0, 0, 0, 29.8e3, 0, 4.86e24, "Venus"},
    {150e9, 0, 0, 0, 24.1e3, 0, 5.97e24, "Earth"},
    {227.9e9, 0, 0, 0, 24e3, 0, 6.42e23, "Mars"},
    {778.5e9, 0, 0, 0, 13.1e3, 0, 1.89e27, "Jupiter"},
    {1433.5e9, 0, 0, 0, 9.7e3, 0, 5.68e26, "Saturn"},
    {2872.5e9, 0, 0, 0, 6.8e3, 0, 8.68e25, "Uranus"},
    {4495.1e9, 0, 0, 0, 5.4e3, 0, 1.02e26, "Neptune"},
    {0, 0, 0, 0, 0, 0, 0, NULL} // Sentinel
};

void updatePositions(Planet *planets, double dt) {
    for (int i = 0; planets[i].name != NULL; i++) {
        for (int j = i + 1; planets[j].name != NULL; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dz = planets[i].z - planets[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force = (6.674e-11) * planets[i].mass * planets[j].mass / (r * r);
            double theta = atan2(dy, dx);
            double phi = acos(dz / r);
            planets[i].vx += dt * force * cos(theta) * sin(phi) / planets[i].mass;
            planets[i].vy += dt * force * sin(theta) * sin(phi) / planets[i].mass;
            planets[i].vz += dt * force * cos(phi) / planets[i].mass;
            planets[j].vx -= dt * force * cos(theta) * sin(phi) / planets[j].mass;
            planets[j].vy -= dt * force * sin(theta) * sin(phi) / planets[j].mass;
            planets[j].vz -= dt * force * cos(phi) / planets[j].mass;
        }
        planets[i].x += dt * planets[i].vx;
        planets[i].y += dt * planets[i].vy;
        planets[i].z += dt * planets[i].vz;
    }
}

void printPositions(Planet *planets) {
    for (int i = 0; planets[i].name != NULL; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    double dt = 3600; // 1 hour
    for (int i = 0; i < 1000; i++) {
        updatePositions(planets, dt);
        printPositions(planets);
    }
    return 0;
}