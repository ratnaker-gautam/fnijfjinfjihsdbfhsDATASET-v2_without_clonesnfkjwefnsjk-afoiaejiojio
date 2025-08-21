//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct CelestialObject {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialObject;

void simulateSolarSystem(CelestialObject *objects) {
    int i, j;
    double dt = 0.01;
    double G = 6.674e-11;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (i != j) {
                double dx = objects[i].x - objects[j].x;
                double dy = objects[i].y - objects[j].y;
                double dz = objects[i].z - objects[j].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * objects[i].mass * objects[j].mass / distance * distance;
                objects[i].vx += force * dx / objects[i].mass * dt;
                objects[i].vy += force * dy / objects[i].mass * dt;
                objects[i].vz += force * dz / objects[i].mass * dt;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        printf("%s: x = %.2lf, y = %.2lf, z = %.2lf\n", objects[i].name, objects[i].x, objects[i].y, objects[i].z);
    }
}

int main() {
    CelestialObject objects[10] = {
        {"Sun", 998000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mercury", 0.055, -1.52e11, 0.0, 0.0, -3.0, 0.0, 0.0},
        {"Venus", 0.081, -1.52e11, 0.0, 0.0, -2.4, 0.0, 0.0},
        {"Earth", 0.098, -1.52e11, 0.0, 0.0, -1.6, 0.0, 0.0},
        {"Mars", 0.048, -1.52e11, 0.0, 0.0, -1.8, 0.0, 0.0},
        {"Jupiter", 318, -5.20e11, 0.0, 0.0, -0.1, 0.0, 0.0},
        {"Saturn", 95, -5.20e11, 0.0, 0.0, 0.1, 0.0, 0.0},
        {"Uranus", 14.5, -5.20e11, 0.0, 0.0, 0.1, 0.0, 0.0},
        {"Neptune", 17.2, -5.20e11, 0.0, 0.0, -0.1, 0.0, 0.0},
        {"Pluto", 0.002, -5.20e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    simulateSolarSystem(objects);

    return 0;
}